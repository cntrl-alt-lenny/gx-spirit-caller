#include "ov004_wifi.h"
#include <nitro/wm_state.h>

int func_ov004_021f7d38(void)
{
    data_ov004_02293c2c->stopped = 1;
    WM_ReadStatus((int *)&data_ov004_02293c2c->status);
    if (data_ov004_02293c2c->status.state != 2) {
        if (WM_Reset((void (*)(Callback *))func_ov004_021f7c54) != 2) {
            return 0;
        }
        do {
            WM_ReadStatus((int *)&data_ov004_02293c2c->status);
        } while (data_ov004_02293c2c->status.state != 2);
    }
    if (WM_End((void (*)(Callback *))func_ov004_021f7c54) != 2) {
        return 0;
    }
    return 1;
}
