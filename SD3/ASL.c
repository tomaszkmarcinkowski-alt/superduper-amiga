#include "SD.h"
#include <libraries/asl.h>
#include <proto/asl.h>
#include <proto/intuition.h>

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
                                            { TAG_IGNORE, 0 },
											{ ASL_FuncFlags, FILF_PATGAD | FILF_NEWIDCMP },
											{ TAG_DONE, NULL }	};

unsigned char *GetFile(void) {

	unsigned char *AS = NULL;
	unsigned int n;
	struct TagItem *t = &Tags[3];

	Tags[3].ti_Data = (ULONG)WindowPointer(WIN_MAIN);
    Tags[4].ti_Tag = AslBase && AslBase->lib_Version >= 38 ? ASLFR_SleepWindow : TAG_IGNORE;
    Tags[4].ti_Data = TRUE;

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

/* ADF images and the Virtual Disk setting use separate paths. */
static unsigned char ChoosePath(unsigned char *out, unsigned char save, unsigned char device) {
    struct FileRequester *req;
    struct TagItem tags[7];
    struct Requester guard;
    struct Window *parent;
    unsigned next = 4;
    unsigned char blocked = FALSE;
    unsigned char chosen;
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
    tags[0].ti_Tag = ASL_Hail;
    tags[0].ti_Data = (ULONG)(device ? "Select Virtual Disk device" :
                            (save ? "Save ADF image" : "Open ADF image"));
    tags[1].ti_Tag = ASL_Window;
    parent = WindowPointer(device ? WIN_OPTIONS : WIN_MAIN);
    tags[1].ti_Data = (ULONG)parent;
    tags[2].ti_Tag = ASL_FuncFlags;
    tags[2].ti_Data = FILF_PATGAD | FILF_NEWIDCMP | (save ? FILF_SAVE : 0);
    tags[3].ti_Tag = ASL_Pattern;
    tags[3].ti_Data = (ULONG)(device ? "#?.device" : "#?.adf");
    if (asl->lib_Version >= 38) {
        tags[next].ti_Tag = ASLFR_SleepWindow;
        tags[next++].ti_Data = TRUE;
    } else if (parent) {
        /* Native modal protection on V37, without changing any gadget's
         * enabled/selected state. A separate IDCMP lets ASL receive input. */
        InitRequester(&guard);
        if (!Request(&guard, parent)) {
            __FreeAslRequest_base(asl, req);
            Acknowledge("Cannot open ASL file requester.");
            return FALSE;
        }
        blocked = TRUE;
    }
    if (device) {
        tags[next].ti_Tag = ASL_Dir;
        tags[next++].ti_Data = (ULONG)"DEVS:";
    }
    tags[next].ti_Tag = TAG_DONE;
    tags[next].ti_Data = 0;
    chosen = __AslRequest_base(asl, req, tags);
    if (blocked) EndRequest(&guard, parent);
    if (chosen && req->rf_File && *req->rf_File) {
        if (device) {
            /* OpenDevice expects the registered device name here, not the
             * requester's selected drawer or typed device/volume path. */
            unsigned char *leaf=(unsigned char *)FilePart(req->rf_File);
            unsigned len=leaf?strlen(leaf):0;
            if(len>7 && len<sizeof(path) && !Stricmp(leaf+len-7,".device"))
                accepted = !SetDeviceName(leaf);
        } else if (req->rf_Dir && strlen(req->rf_Dir) < sizeof(path)) {
            strcpy(path, req->rf_Dir);
            if (AddPart(path, req->rf_File, sizeof(path))) {
                strcpy(out,path);
                accepted = TRUE;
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

unsigned char ChooseVirtualDevice(void) {
    return ChoosePath(NULL,FALSE,TRUE);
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
