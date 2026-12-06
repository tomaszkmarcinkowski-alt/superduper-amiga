#include "SD.h"
#include "adf.h"

#define ADF_PHYSICAL_UNITS 4
struct AdfDrive {
    struct IOExtTD *request;
    unsigned char opened, inhibited;
};

static int diskIO(struct AdfDrive *d, unsigned command, void *data, ULONG bytes,
                  ULONG offset)
{
    struct IOStdReq *io=&d->request->iotd_Req;
    io->io_Command=command;
    io->io_Data=data;
    io->io_Length=bytes;
    io->io_Offset=offset;
    io->io_Flags=0;
    io->io_Actual=0;
    return DoIO((struct IORequest *)io);
}

static int openDrive(struct AdfDrive *d, struct MsgPort *port,
                     unsigned unit, int dest, unsigned *sectors)
{
    struct DriveGeometry g={0};
    d->request=CreateIORequest(port,sizeof(*d->request));
    if(!d->request)return ERR_IO;
    if(OpenDevice(TD_NAME,unit,(struct IORequest *)d->request,0))return ERR_IO;
    d->opened=1;
    /* Inhibit the DOS handler before absolute sector I/O. */
    if(!Inhibit(df[unit],DOSTRUE))return ERR_IO;
    d->inhibited=1;
    if(diskIO(d,TD_CHANGESTATE,NULL,0,0) || d->request->iotd_Req.io_Actual)
        return ERR_ADFNOMEDIA;
    if(diskIO(d,TD_CHANGENUM,NULL,0,0))return ERR_IO;
    d->request->iotd_Count=d->request->iotd_Req.io_Actual;
    if(diskIO(d,TD_GETGEOMETRY,&g,sizeof(g),0))return ERR_IO;
    if(g.dg_SectorSize!=ADF_SECTOR_BYTES || (g.dg_TrackSectors!=ADF_SECTORS && g.dg_TrackSectors!=ADF_HD_SECTORS) ||
       g.dg_TotalSectors!=g.dg_TrackSectors*ADF_TRACKS ||
       (g.dg_Cylinders && g.dg_Cylinders!=ADF_CYLINDERS) ||
       (g.dg_Heads && g.dg_Heads!=ADF_HEADS) ||
       (g.dg_CylSectors && g.dg_CylSectors!=g.dg_TrackSectors*ADF_HEADS) ||
       (*sectors && *sectors!=g.dg_TrackSectors))return ERR_ADFSIZE;
    if(dest && (diskIO(d,TD_PROTSTATUS,NULL,0,0) || d->request->iotd_Req.io_Actual))
        return ERR_ADFPROTECTED;
    *sectors=(unsigned)g.dg_TrackSectors;
    return 0;
}

static int overlapsFileVolume(unsigned char *path,int source,unsigned dest)
{
    struct DevProc *file=GetDeviceProc(path,NULL),*disk;
    unsigned i;
    int overlap=0;
    if(!file)return ERR_CANTOPENFILE;
    for(i=0;i<ADF_PHYSICAL_UNITS;++i) {
        if(!(dest&(1u<<i)) && (int)i!=source)continue;
        disk=GetDeviceProc(df[i],NULL);
        if(disk) {
            overlap=(disk->dvp_Port==file->dvp_Port);
            FreeDeviceProc(disk);
        }
        if(overlap)break;
    }
    FreeDeviceProc(file);
    return overlap?ERR_ADFSAMEVOLUME:0;
}

/* Runs as the existing copier process, never using raw disk.resource state.
 * A complete DD or HD track is formatted in one guarded request; this also
 * supports blank writable disks that do not already have readable tracks. */
int AdfTransferDisk(unsigned char *path, int source, unsigned dest, int verify,
                    int (*poll)(void), void (*progress)(unsigned))
{
    struct AdfDrive drives[ADF_PHYSICAL_UNITS]={{0}};
    struct MsgPort *port=NULL;
    unsigned char *data=NULL,*check=NULL;
    unsigned i,t,sectors=0,trackBytes;
    int rc=0,exportFile=(source>=0);
    if(source>=ADF_PHYSICAL_UNITS || source< -1 || (dest&~15u) ||
       (exportFile && dest) ||
       (!exportFile && !dest))
        return ERR_IO;
    /* Open the ADF before opening devices to validate its size before any
     * destination disks are altered. Opening for export uses a private drawer. */
    rc=overlapsFileVolume(path,source,dest);
    if(rc)goto done;
    rc=exportFile?0:AdfOpenInput(path,&sectors);
    if(rc) { if(rc==ERR_WRONGTYPE)rc=ERR_ADFSIZE; goto done; }
    port=CreateMsgPort();
    if(!port) { rc=ERR_IO;goto done; }
    for(i=0;i<ADF_PHYSICAL_UNITS;++i) {
        if(!(dest&(1u<<i)) && (int)i!=source)continue;
        if(!poll())goto done;
        rc=openDrive(drives+i,port,i,(dest&(1u<<i))!=0,&sectors);
        if(rc)goto done;
    }
    trackBytes=sectors*ADF_SECTOR_BYTES;
    data=AllocVec(trackBytes,MEMF_PUBLIC|MEMF_CHIP);
    if(verify && dest)check=AllocVec(trackBytes,MEMF_PUBLIC|MEMF_CHIP);
    if(!data || (verify && dest && !check)) { rc=ERR_IO;goto done; }
    if(exportFile && (rc=AdfOpenOutput(path)))goto done;
    for(t=0;t<ADF_TRACKS;++t) {
        ULONG offset=(ULONG)t*trackBytes;
        if(!poll())break;
        if(source<0)rc=AdfReadLinear(data,trackBytes);
        else if(diskIO(drives+source,ETD_READ,data,trackBytes,offset) ||
                drives[source].request->iotd_Req.io_Actual!=trackBytes)
            rc=ERR_ADFDISKREAD;
        if(rc)break;
        for(i=0;i<ADF_PHYSICAL_UNITS;++i) if(dest&(1u<<i)) {
            if(!poll())goto done;
            if(diskIO(drives+i,ETD_FORMAT,data,trackBytes,offset) ||
               diskIO(drives+i,ETD_UPDATE,NULL,0,0)) {rc=ERR_ADFDISKWRITE;goto done;}
            if(check && (diskIO(drives+i,ETD_CLEAR,NULL,0,0) ||
               diskIO(drives+i,ETD_READ,check,trackBytes,offset) ||
               drives[i].request->iotd_Req.io_Actual!=trackBytes ||
               memcmp(data,check,trackBytes))) {rc=ERR_ADFVERIFY;goto done;}
        }
        if(exportFile && (rc=AdfWriteLinear(data,trackBytes)))break;
        progress(t);
    }
    if(exportFile && !rc && t==ADF_TRACKS && poll()) AdfFinish(1);
done:
    AdfFinish(0);
    if(!rc && StoreError)rc=StoreError;
    for(i=0;i<ADF_PHYSICAL_UNITS;++i) {
        if(drives[i].opened) {
            (void)diskIO(drives+i,TD_MOTOR,NULL,0,0);
            CloseDevice((struct IORequest *)drives[i].request);
        }
        if(drives[i].request)DeleteIORequest((APTR)drives[i].request);
        if(drives[i].inhibited)Inhibit(df[i],FALSE);
    }
    if(port)DeleteMsgPort(port);
    FreeVec(data);
    FreeVec(check);
    return rc;
}
