#include "SD.h"
#include "adf.h"

/* There is at most one ADF endpoint in an operation. Isolated staging keeps an
 * existing image intact on interruption or output errors. */
static BPTR handle;
static unsigned nextTrack;
static unsigned char writing, staged;
static char target[256], directory[280], image[290], backup[290];

int AdfOpenOutput(unsigned char *path)
{
    BPTR lock;
    char *leaf;
    unsigned attempt;
    strcpy(target,(const char *)path);
    for (attempt=0;attempt<100;++attempt) {
        strcpy(directory,target);
        leaf=FilePart(directory);
        if (!*leaf) return ERR_CANTOPENFILE;
        strcpy(leaf,".sd350-stage-00");
        leaf[13]='0'+attempt/10;
        leaf[14]='0'+attempt%10;
        if ((lock=CreateDir(directory))) break;
    }
    if (!lock) return ERR_IO;
    UnLock(lock);
    strcpy(image,directory);
    strcat(image,"/image");
    strcpy(backup,directory);
    strcat(backup,"/previous");
    writing=staged=1;
    nextTrack=0;
    handle=Open(image,MODE_NEWFILE);
    return handle?0:ERR_IO;
}

int AdfOpenInput(unsigned char *path,unsigned *sectors)
{
    handle=Open(path,MODE_OLDFILE);
    if(!handle)return ERR_CANTOPENFILE;
    if(Seek(handle,0,OFFSET_END)<0 ||
       !(*sectors=adf_sectors_from_size(Seek(handle,0,OFFSET_BEGINNING))))return ERR_WRONGTYPE;
    return 0;
}

int AdfReadLinear(unsigned char *b,unsigned bytes)
{
    return Read(handle,b,bytes)==(long)bytes?0:ERR_IO;
}

int AdfWriteLinear(unsigned char *b,unsigned bytes)
{
    if(Write(handle,b,bytes)!=(long)bytes)return ERR_IO;
    ++nextTrack;
    return 0;
}

/* DOS Rename does not overwrite. Keep the old file until replacement succeeds. */
static int installOutput(void)
{
    BPTR lock;
    struct FileInfoBlock fib;
    lock=Lock(target,ACCESS_READ);
    if(!lock)return IoErr()==ERROR_OBJECT_NOT_FOUND && Rename(image,target);
    if(!Examine(lock,&fib) || fib.fib_DirEntryType>=0) {
        UnLock(lock);
        return 0;
    }
    UnLock(lock);
    if(!Rename(target,backup))return 0;
    if(!Rename(image,target)) {
        Rename(backup,target); /* On rollback failure the original stays in previous. */
        return 0;
    }
    /* If cleanup fails, the replacement is still good, and the previous file
     * is retained under the staging drawer rather than deleted unsafely. */
    DeleteFile(backup);
    return 1;
}

void AdfFinish(int disposition)
{
    if(handle && !Close(handle))StoreError=ERR_IO;
    handle=0;
    if(writing && staged) {
        if(disposition==ADF_COMMIT && !StoreError &&
           (nextTrack!=ADF_TRACKS || !installOutput()))StoreError=ERR_IO;
        DeleteFile(image);
        DeleteFile(directory);
    }
    writing=staged=0;
}
