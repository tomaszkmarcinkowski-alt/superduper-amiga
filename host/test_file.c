/* Exercise the production ADF adapter with AmigaDOS return conventions. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
typedef void *BPTR;
struct FileInfoBlock { long fib_DirEntryType; };
enum { ERR_IO=3, ERR_CANTOPENFILE=6, ERR_WRONGTYPE=7, MODE_NEWFILE=1,
       MODE_OLDFILE, ACCESS_READ, ERROR_OBJECT_NOT_FOUND=ENOENT };
#define OFFSET_BEGINNING SEEK_SET
#define OFFSET_END SEEK_END
static int StoreError, failWrite;
static char *FilePart(char *p) { char *s=strrchr(p,'/'); return s?s+1:p; }
static BPTR CreateDir(char *p) { return mkdir(p,0700)==0?p:NULL; }
static void UnLock(BPTR p) { (void)p; }
static BPTR Open(void *p,int mode) { return fopen(p,mode==MODE_NEWFILE?"wb":"rb"); }
static int Close(BPTR h) { return fclose(h)==0; }
static long Write(BPTR h,unsigned char *p,long n) { return failWrite?-1:(long)fwrite(p,1,n,h); }
static long Read(BPTR h,unsigned char *p,long n) { return fread(p,1,n,h); }
static long Seek(BPTR h,long pos,int mode) { long old=ftell(h);return fseek(h,pos,mode)?-1:old; }
static BPTR Lock(char *p,int mode) { (void)mode;return access(p,F_OK)==0?p:NULL; }
static int IoErr(void) { return errno; }
static int Rename(char *a,char *b) { return access(b,F_OK)!=0 && rename(a,b)==0; }
static int Examine(BPTR p,struct FileInfoBlock *fib) { struct stat s;if(stat(p,&s))return 0;fib->fib_DirEntryType=S_ISREG(s.st_mode)?-1:1;return 1; }
static int DeleteFile(char *p) { return remove(p)==0; }
#include "adapter.inc"
int main(void)
{
    unsigned char bytes[ADF_HD_SECTORS*ADF_SECTOR_BYTES];
    unsigned char filename[]="test.adf";
    unsigned t,i,sp=0,tracks,bytesPerTrack=ADF_SECTORS*ADF_SECTOR_BYTES;
    FILE *old=fopen("test.adf","wb");
    assert(old); assert(fputs("old",old)>=0);assert(fclose(old)==0);
    memset(bytes,0,sizeof bytes);
    assert(AdfOpenInput(filename,&sp)==ERR_WRONGTYPE);AdfFinish(0);
    assert(!AdfOpenOutput(filename));assert(!AdfWriteLinear(bytes,bytesPerTrack));AdfFinish(1);
    assert(StoreError==ERR_IO);StoreError=0;
    assert(!AdfOpenOutput(filename));failWrite=1;
    assert(AdfWriteLinear(bytes,bytesPerTrack)==ERR_IO);AdfFinish(0);failWrite=0;
    assert(!AdfOpenOutput(filename));assert(!AdfWriteLinear(bytes,bytesPerTrack));AdfFinish(0);
    old=fopen("test.adf","rb");assert(old && fgetc(old)=='o');assert(fseek(old,0,SEEK_END)==0 && ftell(old)==3);fclose(old);
    for(tracks=ADF_SECTORS;tracks<=ADF_HD_SECTORS;tracks+=ADF_SECTORS) {
    bytesPerTrack=tracks*ADF_SECTOR_BYTES;
    assert(!AdfOpenOutput(filename));
    for(t=0;t<160;++t) {
        for(i=0;i<bytesPerTrack;++i)bytes[i]=(t*11+i)%251;
        assert(!AdfWriteLinear(bytes,bytesPerTrack));
    }
    AdfFinish(1);assert(!StoreError);
    assert(!AdfOpenInput(filename,&sp) && sp==tracks);
    for(t=0;t<160;++t) {
        memset(bytes,0,sizeof bytes);assert(!AdfReadLinear(bytes,bytesPerTrack));
        for(i=0;i<bytesPerTrack;++i)assert(bytes[i]==(t*11+i)%251);
    }
    assert(AdfReadLinear(bytes,bytesPerTrack)==ERR_IO);
    AdfFinish(0);
    assert(access(".sd350-stage-00",F_OK)!=0);
    }
    return 0;
}
