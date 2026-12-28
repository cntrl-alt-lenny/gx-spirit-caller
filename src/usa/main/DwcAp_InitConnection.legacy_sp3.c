/* DwcAp_InitConnection: create the wireless access point search. Allocates its five
 * blocks through the caller's functions, clears them, copies the settings and
 * starts the wireless manager. Returns 1, or 0 when that did not start. */
#include <nitro/mi.h>
#include "../game/dwc_session.h"
#include "../game/library_objects.h"

/* Block 8: DwcNetCheckConfig of game/dwc_http.h, what DwcNetCheck_StartCheck is given. That header
 * cannot be included beside game/dwc_session.h: both define DwcAuthConfig. The check gives the
 * same two functions a name where the search gives them a block. */
typedef void *(*CheckAllocFunc)(const char *name, int size);
typedef void (*CheckFreeFunc)(const char *name, void *block, int size);
typedef struct {
    CheckAllocFunc alloc;
    CheckFreeFunc free;
    int unk8;
} CheckConfig;

extern DwcApWork *gDwcApSearch;
extern void *gDwcAp_WorkBlock2;                 /* block 2: the wireless manager's work memory */
extern DwcApSocketSettings *data_0219d8e0;
extern CheckConfig *gDwcApCallbacks;
extern DwcApContext *gDwcApContext;

extern void DwcAp_FreeWorkBlocks(void);
extern void *DwcAp_AllocateWorkBlock(int block, int size);
extern int DWCi_BM_GetApInfo(void *arg);
extern int WCM_Init(void *buffer, unsigned int size);

int DwcAp_InitConnection(DwcLinkSettings *settings) {
    DwcApContext *context;
    DwcApWork *work;
    CheckConfig *checkConfig;
    int result;

    gDwcApContext = (DwcApContext *)settings->alloc(1, sizeof(DwcApContext));
    Fill32(0, gDwcApContext, sizeof(DwcApContext));
    context = gDwcApContext;
    context->alloc = settings->alloc;
    context->free = settings->free;
    context->unk09 = 1;
    context->unk16 = 1;
    context->allocated = 1;

    gDwcApSearch = DwcAp_AllocateWorkBlock(0x10, sizeof(DwcApWork));
    gDwcAp_WorkBlock2 = DwcAp_AllocateWorkBlock(2, WCM_WORK_MIN_SIZE);
    data_0219d8e0 = DwcAp_AllocateWorkBlock(4, sizeof(DwcApSocketSettings));
    gDwcApCallbacks = DwcAp_AllocateWorkBlock(8, sizeof(CheckConfig));
    Fill32(0, gDwcApSearch, sizeof(DwcApWork));
    Fill32(0, gDwcAp_WorkBlock2, WCM_WORK_MIN_SIZE);
    Fill32(0, data_0219d8e0, sizeof(DwcApSocketSettings));
    Fill32(0, gDwcApCallbacks, sizeof(CheckConfig));

    work = gDwcApSearch;
    work->dmaNumber = settings->dmaNumber;
    work->mode = settings->mode;
    checkConfig = gDwcApCallbacks;
    checkConfig->alloc = (CheckAllocFunc)settings->alloc;
    checkConfig->free = (CheckFreeFunc)settings->free;
    checkConfig->unk8 = 0;
    work->unkA = settings->unk0a;
    work->unkB = settings->unk0b;
    DWCi_BM_GetApInfo(work);

    result = WCM_Init(gDwcAp_WorkBlock2, WCM_WORK_MIN_SIZE);
    if (result == 1 || result >= 4) {
        DwcAp_FreeWorkBlocks();
        return 0;
    }
    return 1;
}
