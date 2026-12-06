/* Exercise the ADF transfer loop against a mocked shared raw-drive backend. */
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define MEMF_PUBLIC 1
enum { ERR_IO=3, ERR_CANTOPENFILE=6, ERR_WRONGTYPE=7,
       ERR_ADFSIZE=10, ERR_ADFDISKREAD=12, ERR_ADFDISKWRITE, ERR_ADFSAMEVOLUME=15 };
struct MsgPort { int id; };
struct DevProc { struct MsgPort *dvp_Port; };
#define ADF_TRACK_BYTES (ADF_SECTORS*ADF_SECTOR_BYTES)
#include "adf.h"
static struct MsgPort ports[5];
static struct DevProc handles[5];
static unsigned char media[4][160][ADF_HD_SECTORS*ADF_SECTOR_BYTES], image[160][ADF_HD_SECTORS*ADF_SECTOR_BYTES];
static unsigned images, pub, writes, fullTrack, density=ADF_SECTORS;
static unsigned imageSPT=ADF_SECTORS;
static int mode,stopAt,stopOnRetry,sameVol,wrongSize,StoreError,inputFail,outputFail;
static int badRead,badWrite,badVerify,changed,failTrack,failCount;
static unsigned limit,activeTracks[4],retryPaint[4],failPaint[4],successRetries[4];
static char df[4][5]={"df0:","df1:","df2:","df3:"};

static void *AllocVec(size_t n,int flags) {assert(flags==MEMF_PUBLIC);return malloc(n);}
static void FreeVec(void *p) {free(p);}
static struct DevProc *GetDeviceProc(void *n,void *reuse) {
    unsigned char *s=n;
    unsigned u=s[0]=='d'?s[2]-'0':sameVol?0:4;
    (void)reuse;
    handles[u].dvp_Port=ports+u;
    return handles+u;
}
static void FreeDeviceProc(struct DevProc *p) {(void)p;}
static int fail(int configured,unsigned unit,unsigned t) {
    if((int)t!=failTrack || (int)unit!=configured || !failCount)return 0;
    if(failCount>0)--failCount;
    return 1;
}
static int rawIO(unsigned unit,unsigned t,unsigned char *data,int writing,int verify,
                 unsigned *op) {
    const unsigned bytes=density*ADF_SECTOR_BYTES;
    assert(unit<4 && t<160);
    *op=writing?ADF_DISK_WRITE:ADF_DISK_READ;
    if((int)t==failTrack && (int)unit==changed)return ADF_IO_MEDIA;
    if(!writing) {
        memcpy(data,media[unit][t],bytes);
        return fail(badRead,unit,t)?ADF_IO_RETRY:ADF_IO_OK;
    }
    if(fail(badWrite,unit,t))return ADF_IO_RETRY;
    memcpy(media[unit][t],data,bytes);++writes;
    if(verify) {
        *op=ADF_DISK_VERIFY;
        if(fail(badVerify,unit,t))return ADF_IO_RETRY;
    }
    return ADF_IO_OK;
}
static int AdfOpenInput(unsigned char *p,unsigned *sectors) {(void)p;*sectors=imageSPT;images=0;mode=1;return wrongSize?ERR_WRONGTYPE:0;}
static int AdfOpenOutput(unsigned char *p) {(void)p;images=0;mode=2;return 0;}
static int AdfReadLinear(unsigned char *b,unsigned bytes) {assert(mode==1 && images<160 && bytes==imageSPT*ADF_SECTOR_BYTES);if(inputFail && images==3)return ERR_IO;memcpy(b,image[images++],bytes);return 0;}
static int AdfWriteLinear(unsigned char *b,unsigned bytes) {assert(mode==2 && images<160);if(outputFail && images==3)return ERR_IO;memcpy(image[images++],b,bytes);return 0;}
static void AdfFinish(int disposition) {
    if(disposition){assert(mode==2 && images==160);
        assert(disposition==ADF_COMMIT);++pub;}
    mode=0;
}
#include "transfer.inc"
static int poll(void) {return !stopOnRetry && (stopAt<0 || (int)images<stopAt);}
static unsigned short retries(void) {return (unsigned short)limit;}
static void progress(unsigned t) {assert(t==fullTrack);++fullTrack;}
static void drive(unsigned u,unsigned t,unsigned event,unsigned tries,unsigned op,int error) {
    assert(u<4 && t+1==fullTrack);
    if(event==ADF_DRIVE_ACTIVE)++activeTracks[u];
    if(event==ADF_DRIVE_RETRY) {
        assert(error && op<=ADF_DISK_VERIFY && tries<limit);
        ++retryPaint[u];
        if(stopAt==-2)stopOnRetry=1;
    }
    if(event==ADF_DRIVE_ERROR) {assert(error);++failPaint[u];}
    if(event==ADF_DRIVE_OK)successRetries[u]+=tries;
}
static const struct AdfDiskHooks hooks={poll,retries,progress,drive,rawIO};
static void init(void) {
    fullTrack=pub=writes=images=0;
    limit=2;stopAt=badRead=badWrite=badVerify=changed=failTrack=-1;
    inputFail=outputFail=stopOnRetry=failCount=0;
    memset(activeTracks,0,sizeof activeTracks);memset(retryPaint,0,sizeof retryPaint);
    memset(failPaint,0,sizeof failPaint);memset(successRetries,0,sizeof successRetries);
}
static void finished(void) {assert(!mode);}
static int transfer(unsigned char *p,int src,unsigned dest,int verify) {
    int err=AdfFileDiskConflict(p,src,dest);
    return err?err:AdfTransferDisk(p,src,dest,verify,density,&hooks);
}
int main(void)
{
    unsigned char path[]="image.adf";
    unsigned t,j;
    for(t=0;t<160;++t)
        for(j=0;j<ADF_TRACK_BYTES;++j)
            image[t][j]=(13*t*t+j/63+j*(t+1))&255;
    init();assert(!transfer(path,-1,8,1));
    assert(writes==160 && fullTrack==160 && activeTracks[3]==160 && !activeTracks[0]);
    assert(!memcmp(media[3],image,sizeof image));finished();
    init();memset(image,0,sizeof image);
    assert(!transfer(path,3,0,1));assert(pub==1 && fullTrack==160 && !writes && activeTracks[3]==160 && !activeTracks[0]);
    assert(!memcmp(media[3],image,sizeof image));finished();
    init();stopAt=13;assert(!transfer(path,0,0,1));
    assert(fullTrack==13 && pub==0 && !writes);finished();
    init();wrongSize=1;assert(transfer(path,-1,1,1)==ERR_ADFSIZE);
    assert(!writes);finished();wrongSize=0;
    init();sameVol=1;assert(transfer(path,-1,1,1)==ERR_ADFSAMEVOLUME);
    assert(!writes);finished();sameVol=0;
    init();changed=0;failTrack=0;assert(transfer(path,-1,1,1)==ERR_ADFDISKWRITE);
    assert(fullTrack==1 && !writes && failPaint[0]==1 && !retryPaint[0]);finished();
    init();changed=0;failTrack=7;assert(!transfer(path,-1,3,1));
    assert(writes==167 && fullTrack==160 && activeTracks[0]==8 && activeTracks[1]==160 && failPaint[0]==1);
    finished();
    init();badVerify=0;failTrack=7;failCount=1;assert(!transfer(path,-1,1,1));
    assert(fullTrack==160 && writes==161 && retryPaint[0]==1 && successRetries[0]==1 && !failPaint[0]);finished();
    init();badVerify=0;failTrack=7;failCount=-1;assert(!transfer(path,-1,3,1));
    assert(fullTrack==160 && writes==322 && retryPaint[0]==2 && !successRetries[0] && failPaint[0]==1 &&
           !failPaint[1] && !memcmp(media[1],image,sizeof image));finished();
    init();badWrite=0;failTrack=7;failCount=-1;assert(!transfer(path,-1,3,0));
    assert(fullTrack==160 && writes==319 && retryPaint[0]==2 && failPaint[0]==1 &&
           !failPaint[1] && !memcmp(media[1],image,sizeof image));finished();
    init();badRead=3;failTrack=7;failCount=1;assert(!transfer(path,3,0,1));
    assert(pub==1 && fullTrack==160 && retryPaint[3]==1 && successRetries[3]==1 &&
           !failPaint[3] && !memcmp(media[3],image,sizeof image));finished();
    init();badRead=3;failTrack=7;failCount=-1;assert(!transfer(path,3,0,1));
    assert(pub==1 && fullTrack==160 && retryPaint[3]==2 && failPaint[3]==1 &&
           !successRetries[3] && !memcmp(media[3][8],image[8],ADF_TRACK_BYTES));
    for(j=0;j<ADF_TRACK_BYTES;++j)assert(!image[7][j]);
    finished();
    init();badRead=3;failTrack=7;failCount=-1;stopAt=-2;
    assert(!transfer(path,3,0,1));
    assert(!pub && fullTrack==8 && retryPaint[3]==1 && !failPaint[3]);finished();
    init();inputFail=1;assert(transfer(path,-1,1,1)==ERR_IO);
    assert(writes==3 && !retryPaint[0] && !failPaint[0]);finished();
    init();outputFail=1;assert(transfer(path,3,0,1)==ERR_IO);
    assert(!pub && !retryPaint[3] && !failPaint[3]);finished();
    init();assert(!transfer(path,-1,3,1));
    assert(writes==320 && fullTrack==160);
    assert(!memcmp(media[0],image,sizeof image) && !memcmp(media[1],image,sizeof image));finished();
    init();assert(transfer(path,-1,16,1)==ERR_IO);
    assert(!writes);finished();
    init();assert(transfer(path,3,1,1)==ERR_IO);
    assert(!writes);finished();
    imageSPT=density=ADF_HD_SECTORS;
    for(t=0;t<160;++t)
        for(j=0;j<sizeof image[t];++j)
            image[t][j]=(13*t*t+j/63+j*(t+1))&255;
    init();assert(!transfer(path,-1,9,1));
    assert(writes==320 && !memcmp(media[0],image,sizeof image) && !memcmp(media[3],image,sizeof image));
    finished();
    init();memset(image,0,sizeof image);assert(!transfer(path,3,0,1));
    assert(pub==1 && !memcmp(media[3],image,sizeof image));finished();
    init();imageSPT=ADF_SECTORS;assert(transfer(path,-1,1,1)==ERR_ADFSIZE);
    assert(!writes && !fullTrack);finished();
    return 0;
}
