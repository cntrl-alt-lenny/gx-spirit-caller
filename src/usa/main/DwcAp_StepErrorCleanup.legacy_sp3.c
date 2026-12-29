#include "../game/dwc_ap.h"

int DwcAp_StepErrorCleanup(void) {
    int r = DwcAp_AdvanceShutdown((unsigned char *)DwcAp_GetWorkBlock(1) + 0xa);
    return (r == 1) ? 0x12 : 0x11;
}
