/*
* We link sprintf from amiga.lib, and *NOT* from the C library.
*/

int sprintf(char *, char *,...);
int printf(char *,...);

unsigned char * FindSync(register void *source __asm("a0"), register unsigned short searchlength __asm("d0"));
long ArrangeTrack(register void *source __asm("a0"), register unsigned short searchlength __asm("d0"), register unsigned short secnum __asm("d1"), register struct ExtendedBlitNode *EBN __asm("a2"));
void MFMTrack(register void *source __asm("a0"), register struct ExtendedBlitNode *EBN __asm("a2"));
unsigned short CheckCheckSums(register void *source __asm("a0"), register unsigned short n __asm("d0"));
void RenumberTrack(register void *source __asm("a0"));
unsigned long CompareTracks(register void *source __asm("a0"), register void *firstpartverify __asm("a1"), register void *secondpartverify __asm("a3"), register unsigned short howmuchfirstcompare __asm("d0"), register struct ExtendedBlitNode *EBN __asm("a2"));
void DMAWrite(register void *buffer __asm("a0"), register unsigned short len __asm("d0"), register unsigned char CIAmask __asm("d1"), register ULONG ADKCONmask __asm("d2"));
void DMARead(register void *buffer __asm("a0"), register unsigned short len __asm("d0"), register unsigned char CIAmask __asm("d1"), register ULONG ADKCONmask __asm("d2"));
void StopDMA(void);
void ClearInterrupts(void);
unsigned char GetCIAAPRA(register unsigned char Unit __asm("d0"), register unsigned char CIAMask __asm("d1"), register unsigned char DelayIt __asm("d2"));
void StepHead(register unsigned char Unit __asm("d0"), register unsigned char Flags __asm("d1"));
void MotorOn(register unsigned char DriveMask __asm("d0"));
void MotorOff(register unsigned char DriveMask __asm("d0"));
void DecodeSector(register void *source __asm("a0"), register struct ExtendedBlitNode *EBN __asm("a2"));
void EncodeSector(register void *source __asm("a0"), register struct ExtendedBlitNode *EBN __asm("a2"));
unsigned long DecodeLong(register void *source __asm("a0"));
void EncodeLong(register ULONG data __asm("d0"), register void *source __asm("a0"));
unsigned long CheckSum(register void *source __asm("a0"), register unsigned short len __asm("d1"));
unsigned short CheckBlocks(register unsigned char **pointers __asm("a0"), register unsigned short howmany __asm("d2"));
unsigned short CheckTrack(register unsigned char *Track __asm("a0"), register unsigned short len __asm("d1"));

void InterruptCode(void);
void SoftIntCode(void);
void SoftIntCode2(void);
void SyncIntCode(void);
void SyncIntCode2(void);
void SyncCode(void);

void SetTable(register unsigned char **pointers __asm("a0"), register unsigned short *count __asm("a1"));
void MakeIndexTable(register unsigned short *count __asm("a0"), register unsigned char *indextable __asm("a1"), register unsigned short *temptable __asm("a2"));
unsigned long PreviewLength(register unsigned short *count __asm("a0"), register unsigned char *indextable __asm("a1"));
void BuildTable(register unsigned char *storedtable __asm("a0"), register unsigned char *temptable __asm("a1"));
void ConvertTable(register unsigned char *unpackingtable __asm("a0"), register unsigned char *packingtable __asm("a1"));
void Pack(register unsigned char **sourcepointers __asm("a0"), register unsigned char *dest __asm("a1"), register unsigned char *packingtable __asm("a2"), register unsigned short length __asm("d6"), register unsigned char *secondarybuffer __asm("a3"));
unsigned char * UnPack(register unsigned char *compressed_source __asm("a0"), register unsigned char **destpointers __asm("a1"), register unsigned char *unpackingtable __asm("a2"), register unsigned short length __asm("d6"), register unsigned char *secondarybuffer __asm("a3"));
