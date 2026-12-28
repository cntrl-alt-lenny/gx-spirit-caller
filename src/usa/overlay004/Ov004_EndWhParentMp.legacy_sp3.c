#include "ov004_wifi.h"

int Ov004_EndWhParentMp(void) {
    int result;

    Ov004_SetWhState(3);
    result = WM_EndMP((WmCallback)Ov004_HandleWhParentMpEnded);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
