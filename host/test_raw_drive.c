/* Compile the actual ADF bridge with fake CIA, DMA and codecs. This checks
 * the call ordering; real DMA timings are exercised separately in WinUAE. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "adf.h"
#define CIAF_DSKCHANGE 4
#define CIAF_DSKPROT 8
#define MASK(n) (1u<<(n))
#define TRUE 1
#define FALSE 0
static unsigned char rb[256],vb[256],linear[16];
static unsigned char *ReadBuffer[]={rb},*VerifyBuffer[]={vb};
static unsigned GapSize=32,WriteLength=64;
static unsigned events[32],count,ciaReads,changeAt,protectAt,stoppedAt,codecError;

enum { MEDIA=1, HEAD, HEAD_WAIT, POLL, READ, DMA_WAIT, DECODE, ENCODE, WRITE, VERIFY };
#define RECORD(ev) (events[count++]=(ev))
static unsigned GetCIAAPRA(unsigned unit,int flags,int delay) {
    assert(unit==1 && !flags && delay);
    RECORD(MEDIA);++ciaReads;
    return ciaReads==changeAt?0u:ciaReads==protectAt?CIAF_DSKCHANGE:CIAF_DSKCHANGE|CIAF_DSKPROT;
}
static void MoveHead(unsigned unit,unsigned track) {assert(unit==1 && track==9);RECORD(HEAD);}
static void WaitHeads(void) {RECORD(HEAD_WAIT);}
static int WaitADF(void) {RECORD(POLL);return count!=stoppedAt;}
static void StartRead(unsigned unit,unsigned track,unsigned char *p,int sync) {
    assert(unit==1 && track==9 && p==(sync?vb+8:rb+40));RECORD(READ);
}
static void WaitDMA(void) {RECORD(DMA_WAIT);}
static int StoreADFTrack(unsigned char *p,unsigned unit,unsigned track,unsigned char *d) {
    assert(unit==1 && track==9 && p==rb+40 && d==linear);RECORD(DECODE);return codecError;
}
static int RetrieveADFTrack(unsigned track,unsigned char *p,unsigned char *d) {
    unsigned i;
    assert(track==9 && p==rb+40 && d==linear);
    for(i=8;i<40;++i)assert(rb[i]==0xaa);
    RECORD(ENCODE);return codecError;
}
static void StartWrite(unsigned mask,unsigned track,unsigned char *p,unsigned n,unsigned unit,
                       unsigned char *check,int sync) {
    assert(mask==2 && unit==1 && track==9 && p==rb+8 && n==96 && !check && sync);RECORD(WRITE);
}
static int VerifyTrack(unsigned char *p,unsigned char *q,unsigned unit,unsigned track) {
    assert(p==rb+40 && q==vb+8 && unit==1 && track==9);RECORD(VERIFY);return codecError;
}
#include "raw_drive.inc"

static void reset(void) {
    count=ciaReads=changeAt=protectAt=stoppedAt=codecError=0;
}
static unsigned contains(unsigned event) {
    unsigned i,n=0;
    for(i=0;i<count;++i) n+=(events[i]==event);
    return n;
}
int main(void) {
    unsigned op;
    static const unsigned readPath[]={MEDIA,HEAD,HEAD_WAIT,MEDIA,POLL,READ,DMA_WAIT,MEDIA,DECODE};
    static const unsigned writePath[]={MEDIA,HEAD,HEAD_WAIT,MEDIA,POLL,ENCODE,POLL,MEDIA,WRITE,
                                       DMA_WAIT,MEDIA,POLL,READ,DMA_WAIT,MEDIA,VERIFY};
    reset();
    assert(ADFRawTrack(1,9,linear,0,0,&op)==ADF_IO_OK && op==ADF_DISK_READ);
    assert(count==sizeof(readPath)/sizeof(*readPath) && !memcmp(events,readPath,sizeof(readPath)));
    reset();
    assert(ADFRawTrack(1,9,linear,1,1,&op)==ADF_IO_OK && op==ADF_DISK_VERIFY);
    assert(count==sizeof(writePath)/sizeof(*writePath) && !memcmp(events,writePath,sizeof(writePath)));
    reset();changeAt=1;
    assert(ADFRawTrack(1,9,linear,1,0,&op)==ADF_IO_MEDIA && !contains(HEAD) && !contains(WRITE));
    reset();protectAt=3;
    assert(ADFRawTrack(1,9,linear,1,0,&op)==ADF_IO_MEDIA && contains(ENCODE) && !contains(WRITE));
    reset();stoppedAt=7;
    assert(ADFRawTrack(1,9,linear,1,0,&op)==ADF_IO_STOP && !contains(WRITE));
    reset();changeAt=3;
    assert(ADFRawTrack(1,9,linear,0,0,&op)==ADF_IO_MEDIA && !contains(DECODE));
    reset();codecError=1;
    assert(ADFRawTrack(1,9,linear,0,0,&op)==ADF_IO_RETRY);
    return 0;
}
