#include "ov004_wifi.h"
#include <nitro/wm_state.h>

int func_ov004_021f7ad8(void)
{
    data_ov004_022939cc->stopped = 1;
    WM_ReadStatus((int *)&data_ov004_022939cc->status);
    if (data_ov004_022939cc->status.state != 2) {
        if (WM_Reset((void (*)(Callback *))func_ov004_021f79f4) != 2) {
            return 0;
        }
        do {
            WM_ReadStatus((int *)&data_ov004_022939cc->status);
        } while (data_ov004_022939cc->status.state != 2);
    }
    if (WM_End((void (*)(Callback *))func_ov004_021f79f4) != 2) {
        return 0;
    }
    return 1;
}
