#include "ov004_wifi.h"

int Ov004_StartWhReset(void) {
    int result;

    Ov004_SetWhState(3);
    result = WM_Reset((void (*)(union WmEvent *))Ov004_HandleWhReset);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
