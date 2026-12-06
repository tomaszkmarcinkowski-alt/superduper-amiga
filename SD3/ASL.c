#include "SD.h"
#include <libraries/asl.h>
#include <proto/asl.h>

/* This file is for accessing the ASL file requester if available. */

static struct FileRequester *FileRequester;

/* Keep one optional library reference while the application is open.
 * OpenLibrary handles both resident and on-disk libraries. */
void ASLInit(void) {
    if (!AslBase) AslBase = OpenLibrary("asl.library", 37);
}

unsigned char ASLAvailable(void) {
    return AslBase != NULL;
}


static struct TagItem Tags[]={	{ ASL_Hail, (ULONG)&DefaultTitle },
											{ ASL_Dir, (ULONG)&DefaultDir },
											{ ASL_Pattern, (ULONG)&DefaultPattern },
											{ ASL_Window, NULL },
											{ ASLFR_SleepWindow, TRUE },
											{ ASL_FuncFlags, FILF_PATGAD | FILF_NEWIDCMP },
											{ TAG_DONE, NULL }	};

unsigned char *GetFile(void) {

	unsigned char *AS = NULL;
	unsigned int n;
	struct TagItem *t = &Tags[3];

	Tags[3].ti_Data = (ULONG)WindowPointer(WIN_MAIN);

	if (ASLAvailable()) {
		if (!FileRequester) {
			if (!(FileRequester = AllocFileRequest())) return(NULL);
			t = Tags;
		}
		if (AslRequest(FileRequester, t) &&
			(n = strlen(FileRequester->rf_Dir)+strlen(FileRequester->rf_File)) &&
			(AS = CreateArgstring(FileRequester->rf_Dir, n+4)))
			AddPart(AS, FileRequester->rf_File, n+4);
		return(AS);
	}
	else return(NULL);
}

/* ADF endpoints and the HD Buffer setting use separate paths. */
static unsigned char ChoosePath(unsigned char *out, unsigned char save, unsigned char mode) {
    struct FileRequester *req;
    struct TagItem tags[7];
    unsigned char path[256];
    unsigned char accepted = FALSE;
    struct Library *asl = AslBase;
    if (!asl) {
        Acknowledge("Cannot open ASL file requester.");
        return FALSE;
    }
    req = __AllocAslRequest_base(asl, ASL_FileRequest, NULL);
    if (!req) {
        Acknowledge("Cannot open ASL file requester.");
        return FALSE;
    }
    tags[0].ti_Tag = ASLFR_TitleText;
    tags[0].ti_Data = (ULONG)(mode==2 ? "Select Virtual Disk device" :
                            mode==1 ? "Select HD Buffer file" :
                            (save ? "Save ADF image" : "Open ADF image"));
    tags[1].ti_Tag = ASLFR_Window;
    tags[1].ti_Data = (ULONG)WindowPointer(mode ? WIN_OPTIONS : WIN_MAIN);
    tags[2].ti_Tag = ASL_FuncFlags;
    tags[2].ti_Data = FILF_PATGAD | (save ? FILF_SAVE : 0);
    tags[3].ti_Tag = ASLFR_InitialPattern;
    tags[3].ti_Data = (ULONG)(mode==2 ? "#?.device" : mode ? "#?" : "#?.adf");
    tags[4].ti_Tag = ASLFR_SleepWindow;
    tags[4].ti_Data = TRUE;
    tags[5].ti_Tag = mode==2 ? ASLFR_InitialDrawer : TAG_DONE;
    tags[5].ti_Data = mode==2 ? (ULONG)"DEVS:" : 0;
    tags[6].ti_Tag = TAG_DONE;
    tags[6].ti_Data = 0;
    if (__AslRequest_base(asl, req, tags) && req->rf_File && *req->rf_File) {
        if (mode==2) {
            /* OpenDevice expects the registered device name here, not the
             * requester's selected drawer or typed device/volume path. */
            unsigned char *leaf=(unsigned char *)FilePart(req->rf_File);
            unsigned len=leaf?strlen(leaf):0;
            if(len>7 && len<sizeof(path) && !Stricmp(leaf+len-7,".device"))
                accepted = !SetDeviceName(leaf);
        } else if (req->rf_Dir && strlen(req->rf_Dir) < sizeof(path)) {
            strcpy(path, req->rf_Dir);
            if (AddPart(path, req->rf_File, sizeof(path))) {
                if (mode==1) accepted = !SetBufferName(path);
                else { strcpy(out,path); accepted = TRUE; }
            }
        }
        if (!accepted) Acknowledge("Cannot use the selected path.");
    }
    __FreeAslRequest_base(asl, req);
    return accepted;
}

unsigned char ChooseADF(unsigned char *out, unsigned char save) {
    return ChoosePath(out,save,FALSE);
}

unsigned char ChooseBufferFile(void) {
    return ChoosePath(NULL,FALSE,TRUE);
}

unsigned char ChooseVirtualDevice(void) {
    return ChoosePath(NULL,FALSE,2);
}

void ASLFreeFileReq(void) {
	if (FileRequester) {
		FreeFileRequest(FileRequester);
		FileRequester = NULL;
	}
	if (AslBase) {
		CloseLibrary(AslBase);
		AslBase = NULL;
	}
}
