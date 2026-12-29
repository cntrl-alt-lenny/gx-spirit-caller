#include "../game/wireless_library.h"


int WM_StartParent(WmCallback callback) {
    return WMi_StartParentEx(callback, 0x1);
}
