/* One step of closing the connection. Returns 1 when it is closed (state 0 or 0x12) and the memory
 * is free, else 0. */
#include "game/dwc_ap.h"

extern void DwcAp_SetState(unsigned char level);

int DwcAp_StepShutdown(void) {
    unsigned char b = (unsigned char)DwcAp_GetState();
    if (b == 0 || b == 0x12) {
        DwcAp_FreeWorkBlocks();
        return 1;
    }
    DwcAp_AdvanceShutdown(&b);
    DwcAp_SetState(b);
    return 0;
}
