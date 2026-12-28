/* WM_SetWEPKey: sets the encryption key of the radio; mode 0 uses none. */
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

#define WEP_KEY_SIZE 0x50

int WM_SetWEPKey(WmCallback callback, int mode, void *key) {
    int result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    if ((unsigned int)mode > 3) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (mode != 0) {
        if (key == 0) {
            return WM_ERRCODE_INVALID_PARAM;
        }
        DC_StoreRange(key, WEP_KEY_SIZE);
    }
    WMi_SetCallbackTable(WM_COMMAND_SET_WEP_KEY, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_SET_WEP_KEY, 2, mode, key);
    if (result == 0) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
