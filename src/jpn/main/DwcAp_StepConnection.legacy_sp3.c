#include <nitro/os_irq.h>

extern unsigned int DwcAp_GetState(void);
extern int DwcAp_StartWireless(void);
extern int DwcAp_StepSearch(void);
/* A byte parameter changes the narrowing instructions here. */
extern void DwcAp_SetState(int level);
extern int DwcAp_StepAssociation(void);
extern int DwcAp_StepRadioCleanup(void);
extern unsigned int DwcAp_StepNetworkSetup(void);
extern int DwcAp_StepErrorCleanup(void);
extern int DwcAp_CheckOtherSlotNamePrefix(void);
extern void DwcAp_ReleaseSetupBlocks(void);

int DwcAp_StepConnection(void) {
    unsigned int state;
    int saved;
    int r;

    state = DwcAp_GetState();
    if (state == 1) {
        state = DwcAp_StartWireless();
    } else if (state < 7) {
        saved = OS_DisableIrq();
        state = DwcAp_StepSearch();
        DwcAp_SetState(state);
        OS_RestoreIrq(saved);
    } else if (state < 9) {
        state = DwcAp_StepAssociation();
    } else if (state < 10) {
        state = DwcAp_StepRadioCleanup();
    } else if (state < 0x10) {
        state = DwcAp_StepNetworkSetup();
    } else if (state == 0x11) {
        state = DwcAp_StepErrorCleanup();
    }
    DwcAp_SetState(state);
    if (state == 0x10) {
        r = DwcAp_CheckOtherSlotNamePrefix();
        DwcAp_ReleaseSetupBlocks();
        return r;
    }
    if (state != 0x12) {
        return 0;
    }
    DwcAp_ReleaseSetupBlocks();
    return -1;
}
