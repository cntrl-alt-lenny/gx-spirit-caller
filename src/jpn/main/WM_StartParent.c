#include "../game/wireless_library.h"


extern int WMi_StartParentEx(void *callback, int option);

int WM_StartParent(WmCallback callback) {
    return WMi_StartParentEx(callback, 0x1);
}
