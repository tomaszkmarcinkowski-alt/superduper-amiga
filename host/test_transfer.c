/* Exercise the complete ADF endpoint engine with change-safe mocked devices. */
#include <assert.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long ULONG;
typedef void *APTR;
#define NULLPTR ((void *)0)
#define TD_NAME "trackdisk.device"
#define MEMF_PUBLIC 1
#define MEMF_CHIP 2
#define DOSTRUE 1
#define FALSE 0
enum { ERR_IO=3, ERR_CANTOPENFILE=6, ERR_WRONGTYPE=7, ERR_ADFNOMEDIA=9,
       ERR_ADFSIZE, ERR_ADFPROTECTED, ERR_ADFDISKREAD, ERR_ADFDISKWRITE,
       ERR_ADFVERIFY, ERR_ADFSAMEVOLUME };
enum { TD_CHANGESTATE=1, TD_CHANGENUM, TD_GETGEOMETRY, TD_PROTSTATUS,
       ETD_READ, ETD_FORMAT, ETD_UPDATE, ETD_CLEAR, TD_MOTOR };
struct MsgPort { int id; };
struct IOStdReq { unsigned io_Command;void *io_Data; ULONG io_Length,io_Offset,io_Actual; unsigned io_Flags; };
struct IORequest { struct IOStdReq data; };
struct IOExtTD { struct IOStdReq iotd_Req;ULONG iotd_Count;void *iotd_SecLabel; unsigned unit; };
struct DriveGeometry { unsigned dg_SectorSize,dg_TotalSectors,dg_TrackSectors,dg_Cylinders,dg_Heads,dg_CylSectors; };
struct DevProc { struct MsgPort *dvp_Port; };
#define ADF_TRACK_BYTES (ADF_SECTORS*ADF_SECTOR_BYTES)
#include "adf.h"
static struct MsgPort ports[5];
static struct DevProc handles[5];
static unsigned char media[4][160][ADF_HD_SECTORS*ADF_SECTOR_BYTES], image[160][ADF_HD_SECTORS*ADF_SECTOR_BYTES];
static unsigned images, pub, writes, opened, closed, portCount, inhibited, fullTrack;
static unsigned imageSPT=ADF_SECTORS, spt[4]={ADF_SECTORS,ADF_SECTORS,ADF_SECTORS,ADF_SECTORS};
static int wrongGeometry;
static int mode, stopAt, corruption, writeProtect, sameVol, wrongSize, changed, StoreError;
static char df[4][5]={"df0:","df1:","df2:","df3:"};

static struct MsgPort *CreateMsgPort(void) { ++portCount;return ports; }
static void DeleteMsgPort(struct MsgPort *p) {assert(portCount && p==ports);--portCount;}
static void *CreateIORequest(struct MsgPort *p,size_t n) {assert(p==ports);return calloc(1,n);}
static void DeleteIORequest(void *p) {free(p);}
static void *AllocVec(size_t n,int flags) {assert(flags==(MEMF_PUBLIC|MEMF_CHIP));return malloc(n);}
static void FreeVec(void *p) {free(p);}
static int OpenDevice(const char *n,unsigned u,struct IORequest *io,int f) { assert(!strcmp(n,TD_NAME) && u<4 && !f); ++opened; ((struct IOExtTD *)io)->unit=u;return 0; }
static void CloseDevice(struct IORequest *io) {(void)io;++closed;}
static int Inhibit(char *n,int lock) { unsigned m=1u<<(n[2]-'0');if(lock)inhibited|=m;else inhibited&=~m;return 1; }
static struct DevProc *GetDeviceProc(void *n,void *reuse) {
    unsigned char *s=n;
    unsigned u=s[0]=='d'?s[2]-'0':sameVol?0:4;
    (void)reuse;
    handles[u].dvp_Port=ports+u;
    return handles+u;
}
static void FreeDeviceProc(struct DevProc *p) {(void)p;}
static int DoIO(struct IORequest *req) {
    struct IOExtTD *d=(void *)req;
    struct IOStdReq *s=&d->iotd_Req;
    struct DriveGeometry *g;
    unsigned u=d->unit, trackBytes=spt[u]*ADF_SECTOR_BYTES;
    unsigned t=(unsigned)(s->io_Offset/trackBytes);
    assert(inhibited&(1u<<u));
    switch(s->io_Command) {
    case TD_CHANGESTATE: s->io_Actual=0;break;
    case TD_CHANGENUM: s->io_Actual=7;break;
    case TD_GETGEOMETRY:
        g=s->io_Data; g->dg_SectorSize=512;g->dg_TotalSectors=ADF_TRACKS*spt[u];g->dg_TrackSectors=spt[u];
        g->dg_Cylinders=wrongGeometry?81:80;g->dg_Heads=2;g->dg_CylSectors=2*spt[u];break;
    case TD_PROTSTATUS: s->io_Actual=(writeProtect & (1u<<u))!=0;break;
    case ETD_READ:
        assert(d->iotd_Count==7 && s->io_Length==trackBytes && t<160);
        memcpy(s->io_Data,media[u][t],trackBytes);s->io_Actual=trackBytes;
        if(corruption)((unsigned char *)s->io_Data)[0]^=1;
        break;
    case ETD_FORMAT:
        assert(d->iotd_Count==7 && s->io_Length==trackBytes && t<160);
        if(changed)return -1;
        memcpy(media[u][t],s->io_Data,trackBytes);++writes;
        break;
    case ETD_UPDATE:case ETD_CLEAR: assert(d->iotd_Count==7);break;
    case TD_MOTOR: break;
    default:assert(0);
    }
    return 0;
}
static int AdfOpenInput(unsigned char *p,unsigned *sectors) {(void)p;*sectors=imageSPT;images=0;mode=1;return wrongSize?ERR_WRONGTYPE:0;}
static int AdfOpenOutput(unsigned char *p) {(void)p;images=0;mode=2;return 0;}
static int AdfReadLinear(unsigned char *b,unsigned bytes) {assert(mode==1 && images<160 && bytes==imageSPT*ADF_SECTOR_BYTES);memcpy(b,image[images++],bytes);return 0;}
static int AdfWriteLinear(unsigned char *b,unsigned bytes) {assert(mode==2 && images<160);memcpy(image[images++],b,bytes);return 0;}
static void AdfFinish(int commit) {if(commit){assert(mode==2 && images==160);++pub;}mode=0;}
#include "transfer.inc"
static int poll(void) {return stopAt<0 || (int)fullTrack<stopAt;}
static void progress(unsigned t) {assert(t==fullTrack);++fullTrack;}
static void init(void) {fullTrack=pub=writes=opened=closed=inhibited=images=0;stopAt=-1;}
static void finished(void) {assert(!portCount && !inhibited && opened==closed && !mode);}
int main(void)
{
    unsigned char path[]="image.adf";
    unsigned t,j;
    for(t=0;t<160;++t)
        for(j=0;j<ADF_TRACK_BYTES;++j)
            image[t][j]=(13*t*t+j/63+j*(t+1))&255;
    init();assert(!AdfTransferDisk(path,-1,8,1,poll,progress));
    assert(writes==160 && fullTrack==160);
    assert(!memcmp(media[3],image,sizeof image));finished();
    init();memset(image,0,sizeof image);
    assert(!AdfTransferDisk(path,3,0,1,poll,progress));assert(pub==1 && fullTrack==160 && !writes);
    assert(!memcmp(media[3],image,sizeof image));finished();
    init();stopAt=13;assert(!AdfTransferDisk(path,0,0,1,poll,progress));
    assert(fullTrack==13 && pub==0 && !writes);finished();
    init();writeProtect=1;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFPROTECTED);
    assert(!fullTrack && !writes);finished();writeProtect=0;
    init();wrongSize=1;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFSIZE);
    assert(!opened && !writes);finished();wrongSize=0;
    init();sameVol=1;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFSAMEVOLUME);
    assert(!opened && !writes);finished();sameVol=0;
    init();changed=1;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFDISKWRITE);
    assert(!fullTrack && !writes);finished();changed=0;
    init();corruption=1;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFVERIFY);
    assert(!fullTrack && writes==1);finished();corruption=0;
    init();assert(!AdfTransferDisk(path,-1,3,1,poll,progress));
    assert(writes==320 && fullTrack==160 && opened==2);
    assert(!memcmp(media[0],image,sizeof image) && !memcmp(media[1],image,sizeof image));finished();
    init();writeProtect=2;assert(AdfTransferDisk(path,-1,3,1,poll,progress)==ERR_ADFPROTECTED);
    assert(opened==2 && !writes && !fullTrack);finished();writeProtect=0;
    init();assert(AdfTransferDisk(path,-1,16,1,poll,progress)==ERR_IO);
    assert(!opened && !writes);finished();
    init();assert(AdfTransferDisk(path,3,1,1,poll,progress)==ERR_IO);
    assert(!opened && !writes);finished();
    imageSPT=spt[0]=spt[3]=ADF_HD_SECTORS;
    for(t=0;t<160;++t)
        for(j=0;j<sizeof image[t];++j)
            image[t][j]=(13*t*t+j/63+j*(t+1))&255;
    init();assert(!AdfTransferDisk(path,-1,9,1,poll,progress));
    assert(writes==320 && !memcmp(media[0],image,sizeof image) && !memcmp(media[3],image,sizeof image));
    finished();
    init();memset(image,0,sizeof image);assert(!AdfTransferDisk(path,3,0,1,poll,progress));
    assert(pub==1 && !memcmp(media[3],image,sizeof image));finished();
    init();assert(AdfTransferDisk(path,-1,3,1,poll,progress)==ERR_ADFSIZE);
    assert(opened==2 && !writes && !fullTrack);finished();
    init();imageSPT=ADF_SECTORS;assert(AdfTransferDisk(path,-1,1,1,poll,progress)==ERR_ADFSIZE);
    assert(!writes && !fullTrack);finished();
    init();wrongGeometry=1;assert(AdfTransferDisk(path,3,0,1,poll,progress)==ERR_ADFSIZE);
    assert(!pub && !writes && !fullTrack);finished();
    return 0;
}
