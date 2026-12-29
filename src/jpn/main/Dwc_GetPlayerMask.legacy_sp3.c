#include "../game/dwc_status.h"

extern void *gDwcControl;      /* tested for NULL only */

int Dwc_GetPlayerMask(void) {
    unsigned char *out;
    if (gDwcControl == 0) return 0;
    {
        int r = Dwc_GetPlayerList(&out);
        return Dwc_MakePlayerMask(out, r);
    }
}
