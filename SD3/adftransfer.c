#include "SD.h"
#include "adf.h"

#define ADF_PHYSICAL_UNITS 4
int AdfFileDiskConflict(unsigned char *path,int source,unsigned dest)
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

enum { TRACK_OK, TRACK_BAD, TRACK_TERMINAL, TRACK_STOP };

static int transferTrack(unsigned unit,unsigned t,unsigned char *data,
                         int write,int verify,unsigned retries,const struct AdfDiskHooks *hooks)
{
    unsigned tries=0,operation=0;
    int result;
    for(;;) {
        if(!hooks->poll())return TRACK_STOP;
        if(!tries)hooks->drive(unit,t,ADF_DRIVE_ACTIVE,0,0,0);
        result=hooks->io(unit,t,data,write,verify,&operation);
        if(result==ADF_IO_STOP)return TRACK_STOP;
        if(result==ADF_IO_OK) {
            hooks->drive(unit,t,ADF_DRIVE_OK,tries,operation,0);
            return TRACK_OK;
        }
        if(result!=ADF_IO_RETRY || tries==retries) {
            hooks->drive(unit,t,ADF_DRIVE_ERROR,tries,operation,result);
            return result==ADF_IO_RETRY?TRACK_BAD:TRACK_TERMINAL;
        }
        hooks->drive(unit,t,ADF_DRIVE_RETRY,tries,operation,result);
        ++tries;
    }
}

/* ADF is only the byte stream. The copier supplies its normal raw-drive
 * I/O and owns disk.resource, motors, and memory for the DMA buffers. */
int AdfTransferDisk(unsigned char *path,int source,unsigned dest,int verify,
                    unsigned sectors,const struct AdfDiskHooks *hooks)
{
    unsigned char *data=NULL;
    unsigned i,t,imageSectors=0,trackBytes;
    int rc=0,exportFile=(source>=0);
    unsigned active=dest;
    if(source>=ADF_PHYSICAL_UNITS || source< -1 || (dest&~15u) ||
       (exportFile && dest) || (!exportFile && !dest))return ERR_IO;
    if(sectors!=ADF_SECTORS && sectors!=ADF_HD_SECTORS)return ERR_ADFSIZE;
    if(!exportFile) {
        rc=AdfOpenInput(path,&imageSectors);
        if(rc==ERR_WRONGTYPE || (!rc && imageSectors!=sectors))rc=ERR_ADFSIZE;
        if(rc)goto done;
    }
    trackBytes=sectors*ADF_SECTOR_BYTES;
    data=AllocVec(trackBytes,MEMF_PUBLIC);
    if(!data) {rc=ERR_IO;goto done;}
    if(exportFile && (rc=AdfOpenOutput(path)))goto done;
    for(t=0;t<ADF_TRACKS;++t) {
        unsigned retries;
        int result;
        if(!hooks->poll())goto done;
        hooks->track(t);
        retries=hooks->retryLimit();
        if(source<0) {
            if((rc=AdfReadLinear(data,trackBytes)))goto done;
        } else {
            result=transferTrack((unsigned)source,t,data,0,0,retries,hooks);
            if(result==TRACK_STOP)goto done;
            if(result==TRACK_TERMINAL){rc=ERR_ADFDISKREAD;goto done;}
            if(result==TRACK_BAD)memset(data,0,trackBytes);
        }
        for(i=0;i<ADF_PHYSICAL_UNITS;++i) if(active&(1u<<i)) {
            result=transferTrack(i,t,data,1,verify,retries,hooks);
            if(result==TRACK_STOP)goto done;
            if(result==TRACK_TERMINAL) {
                active&=~(1u<<i);
                if(!active){rc=ERR_ADFDISKWRITE;goto done;}
            }
        }
        if(exportFile && (rc=AdfWriteLinear(data,trackBytes)))goto done;
    }
    if(hooks->poll() && exportFile)AdfFinish(ADF_COMMIT);
done:
    AdfFinish(ADF_DISCARD);
    if(!rc && StoreError)rc=StoreError;
    FreeVec(data);
    return rc;
}
