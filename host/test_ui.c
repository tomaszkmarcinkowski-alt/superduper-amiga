#include <assert.h>
#include <string.h>
#include <strings.h>
#define Stricmp strcasecmp
#include <stddef.h>
typedef unsigned long ULONG;
enum { FALSE,TRUE,ASL_Hail,ASL_Window,ASL_FuncFlags,ASL_Pattern,ASLFR_SleepWindow,ASL_Dir,TAG_DONE,WIN_MAIN,WIN_OPTIONS,ASL_FileRequest };
enum { FILF_NEWIDCMP=1,FILF_PATGAD=2,FILF_SAVE=4,STEP_FIRST=128 };
enum { VDNUMBER, RETRY, SCYL, ECYL };
struct FileRequester { char *rf_File,*rf_Dir; };
struct TagItem { ULONG ti_Tag,ti_Data; };
static struct FileRequester req={"disk.adf","work:"};
static int opens,closes,allocFails,blocked,requestFails,requests,ends;
static int library,answer,freed,saveMode,disabled,deviceMode,deviceSaves;
static unsigned short numbers[4];
static struct Library { int lib_Version; } asl = {38}, *AslBase;
struct Window { int unused; };
struct Requester { int Width,Height; };
static struct Window parent;
static void InitRequester(struct Requester *r) {r->Width=r->Height=0;}
static int Request(struct Requester *r,struct Window *p) {assert(r->Width==0 && r->Height==0 && p==&parent && !blocked);++requests;if(requestFails)return 0;blocked=1;return 1;}
static void EndRequest(struct Requester *r,struct Window *p) {assert(r->Width==0 && p==&parent && blocked);++ends;blocked=0;}
static struct FileRequester *FileRequester;
static void FreeFileRequest(struct FileRequester *r) {assert(r==&req);++freed;}
static struct Library *OpenLibrary(char *name,unsigned v) {assert(v==37 && !strcmp(name,"asl.library"));if(!library)return NULL;++opens;return &asl;}
static void CloseLibrary(struct Library *base) {assert(base==&asl);++closes;}
static struct FileRequester *__AllocAslRequest_base(struct Library *base,int t,void *a) {assert(base==&asl && t==ASL_FileRequest && a==NULL);return allocFails?NULL:&req;}
static void __FreeAslRequest_base(struct Library *base,struct FileRequester *r) {assert(base==&asl && r==&req);++freed;}
static void Acknowledge(char *s) {(void)s;}
static struct Window *WindowPointer(int i) {(void)i;return &parent;}
static int __AslRequest_base(struct Library *base,struct FileRequester *r,struct TagItem *t) {
    unsigned i=4;
    assert(base==&asl && r==&req);
    assert(t[2].ti_Tag==ASL_FuncFlags && t[2].ti_Data==(ULONG)(3+(saveMode?4:0)));
    if(asl.lib_Version>=38) {assert(!blocked && t[i].ti_Tag==ASLFR_SleepWindow && t[i].ti_Data==TRUE);++i;}
    else assert(blocked);
    if(deviceMode) {
        assert(!strcmp((char *)t[3].ti_Data,"#?.device"));
        assert(t[i].ti_Tag==ASL_Dir && !strcmp((char *)t[i].ti_Data,"DEVS:"));++i;
    } else assert(!strcmp((char *)t[3].ti_Data,"#?.adf"));
    assert(t[i].ti_Tag==TAG_DONE);
    return answer;
}
static int AddPart(unsigned char *p,char *f,unsigned len) {if(strlen((char *)p)+strlen(f)>=len)return 0;strcat((char *)p,f);return 1;}
static char *FilePart(char *p) {char *leaf=p; for(;*p;++p)if(*p==':'||*p=='/')leaf=p+1;return leaf;}
static int SetDeviceName(unsigned char *p) {assert(!strcmp((char *)p,"qa.device"));++deviceSaves;return 0;}
static int GadgetEnabled(unsigned short field) {(void)field;return !disabled;}
static unsigned short GetGadgetNumber(unsigned short field) {return numbers[field];}
static void SetGadgetNumber(unsigned short field,unsigned short n) {numbers[field]=n;}
#include "ui.inc"
int main(void)
{
    int i;
    unsigned char path[256]="old";
    ASLInit();
    assert(!ASLAvailable() && !opens);
    assert(!ChooseADF(path,0) && !ChooseVirtualDevice());
    assert(!deviceSaves && !strcmp((char *)path,"old"));
    ASLFreeFileReq();
    assert(!closes);
    library=1;
    ASLInit();
    ASLInit();
    assert(ASLAvailable() && opens==1 && closes==0);
    for(saveMode=0;saveMode<=1;++saveMode) {
        answer=0;strcpy((char *)path,"old");assert(!ChooseADF(path,saveMode) && !strcmp((char *)path,"old"));
        answer=1;assert(ChooseADF(path,saveMode) && !strcmp((char *)path,"work:disk.adf"));
    }
    assert(freed==4 && opens==1 && closes==0);
    allocFails=1;assert(!ChooseADF(path,0) && freed==4 && opens==1 && closes==0);
    allocFails=0;saveMode=0;deviceMode=1;req.rf_Dir="DEVS:";req.rf_File="qa.device";answer=0;
    assert(!ChooseVirtualDevice() && deviceSaves==0);
    answer=1;assert(ChooseVirtualDevice() && deviceSaves==1);
    req.rf_File="other:drivers/qa.device";assert(ChooseVirtualDevice() && deviceSaves==2);
    req.rf_File="qa.txt";assert(!ChooseVirtualDevice() && deviceSaves==2);
    asl.lib_Version=37;
    deviceMode=0;answer=0;assert(!ChooseADF(path,0) && requests==1 && ends==1 && !blocked);
    saveMode=1;answer=1;assert(ChooseADF(path,1) && requests==2 && ends==2 && !blocked);
    saveMode=0;deviceMode=1;req.rf_File="qa.device";assert(ChooseVirtualDevice() && requests==3 && ends==3 && !blocked);
    answer=0;assert(!ChooseVirtualDevice() && requests==4 && ends==4 && !blocked);
    requestFails=1;assert(!ChooseVirtualDevice() && requests==5 && ends==4 && !blocked);
    allocFails=1;assert(!ChooseVirtualDevice() && requests==5 && ends==4 && !blocked);
    allocFails=0;
    numbers[ECYL]=79;
    for(i=0;i<4;i++) {
        unsigned short upper=i<2?99:79;
        numbers[i]=0;
        StepOption(STEP_FIRST+2*i);assert(numbers[i]==0);
        if(i==ECYL)numbers[SCYL]=0;
        StepOption(STEP_FIRST+2*i+1);assert(numbers[i]==1);
        disabled=1;StepOption(STEP_FIRST+2*i);assert(numbers[i]==1);disabled=0;
        numbers[i]=upper;StepOption(STEP_FIRST+2*i+1);assert(numbers[i]==upper);
    }
    numbers[SCYL]=numbers[ECYL]=10;
    StepOption(STEP_FIRST+5);StepOption(STEP_FIRST+6);
    assert(numbers[SCYL]==10 && numbers[ECYL]==10);
    ASLFreeFileReq();
    ASLFreeFileReq();
    assert(!ASLAvailable() && opens==1 && closes==1);
    return 0;
}
