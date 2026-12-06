/* A disk-free 68000 integration test of the production objects and ABI. */
#include "SD.h"
#include <stddef.h>
struct ExecBase *SysBase;
struct DosLibrary *DOSBase;
struct GfxBase *GfxBase;
unsigned short SPT = 11;
char StoreError;
static unsigned char sectors[11*512];
static unsigned char name[]="ram:sd350-test.adf";
#define CHECK_LAYOUT(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK_LAYOUT(ebn_data, offsetof(struct ExtendedBlitNode, EBN_P0) == 20);
CHECK_LAYOUT(ebn_task, offsetof(struct ExtendedBlitNode, EBN_Task) == 40);
CHECK_LAYOUT(sync_timer, offsetof(struct SyncIntData, SD_SyncInt_tr) == 8);
CHECK_LAYOUT(soft_server, offsetof(struct SoftIntData, SID_DiskBlockServerData) == 28);

long StdWrapper(void)
{
    unsigned long pair[2], value;
    unsigned t, s, b, format;
    int result = 20;
    SysBase = *(struct ExecBase **)4;
    DOSBase = (struct DosLibrary *)OpenLibrary("dos.library",37);
    if (!DOSBase) return result;
    value = 0xab516ecdUL;
    EncodeLong(value, pair);
    if (pair[0] != value >> 1 || pair[1] != value ||
        DecodeLong(pair) != value ||
        CheckSum(pair,2) != ((pair[0]^pair[1])&0x55555555UL)) goto done;
    if(AdfOpenOutput(name))goto done;
    for(t=0;t<160;++t) {
        for(s=0;s<11;++s)
            for(b=0;b<512;++b) sectors[s*512+b]=(unsigned char)(t*11+s+b);
        if(AdfWriteLinear(sectors,sizeof sectors))goto done;
    }
    AdfFinish(1);
    if(StoreError || AdfOpenInput(name,&format) || format!=11)goto done;
    for(t=0;t<160;++t) {
        if(AdfReadLinear(sectors,sizeof sectors))goto done;
        for(s=0;s<11;++s)
            for(b=0;b<512;++b)
                if(sectors[s*512+b]!=(unsigned char)(t*11+s+b))goto done;
    }
    result = 0;
done:
    AdfFinish(0);
    DeleteFile(name);
    CloseLibrary((struct Library *)DOSBase);
    return result;
}
