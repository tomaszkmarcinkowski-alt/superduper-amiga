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
static int StoreError, failWrite, failClose, failInstall;
static char *FilePart(char *p) { char *s=strrchr(p,'/'); return s?s+1:p; }
static BPTR CreateDir(char *p) { return mkdir(p,0700)==0?p:NULL; }
static void UnLock(BPTR p) { (void)p; }
static BPTR Open(void *p,int mode) { return fopen(p,mode==MODE_NEWFILE?"wb":"rb"); }
static int Close(BPTR h) { return fclose(h)==0 && !failClose; }
static long Write(BPTR h,unsigned char *p,long n) { return failWrite?-1:(long)fwrite(p,1,n,h); }
static long Read(BPTR h,unsigned char *p,long n) { return fread(p,1,n,h); }
static long Seek(BPTR h,long pos,int mode) { long old=ftell(h);return fseek(h,pos,mode)?-1:old; }
static BPTR Lock(char *p,int mode) { (void)mode;return access(p,F_OK)==0?p:NULL; }
static int IoErr(void) { return errno; }
static int Rename(char *a,char *b) { return !(failInstall && !strcmp(FilePart(a),"image")) &&
    access(b,F_OK)!=0 && rename(a,b)==0; }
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
    bytesPerTrack=ADF_SECTORS*ADF_SECTOR_BYTES;
    for(i=0;i<3;++i) {
        /* Stop, failed file close and failed replacement all preserve the old ADF. */
        assert(!AdfOpenOutput(filename));
        memset(bytes,1,bytesPerTrack);
        for(t=0;t<ADF_TRACKS;++t)assert(!AdfWriteLinear(bytes,bytesPerTrack));
        failClose=(i==1);failInstall=(i==2);
        AdfFinish(i==0?ADF_DISCARD:ADF_COMMIT);
        assert(StoreError==(i==0?0:ERR_IO));StoreError=failClose=failInstall=0;
        old=fopen("test.adf","rb");assert(old);
        assert(fseek(old,0,SEEK_END)==0 && ftell(old)==ADF_HD_BYTES);fclose(old);
        assert(access(".sd350-stage-00",F_OK)!=0);
    }
    /* A completed salvage uses the selected name and leaves no separate partial. */
    assert(!AdfOpenOutput(filename));
    for(t=0;t<ADF_TRACKS;++t) {
        memset(bytes,t==7?0:1,bytesPerTrack);
        assert(!AdfWriteLinear(bytes,bytesPerTrack));
    }
    AdfFinish(ADF_COMMIT);assert(!StoreError);
    old=fopen("test.adf","rb");assert(old && fgetc(old)==1);
    assert(fseek(old,7*bytesPerTrack,SEEK_SET)==0);
    for(i=0;i<bytesPerTrack;++i)assert(fgetc(old)==0);
    assert(fgetc(old)==1);
    assert(fseek(old,0,SEEK_END)==0 && ftell(old)==ADF_DD_BYTES);fclose(old);
    assert(access(".sd350-stage-00",F_OK)!=0 && access("partial.adf",F_OK)!=0);
    return 0;
}
