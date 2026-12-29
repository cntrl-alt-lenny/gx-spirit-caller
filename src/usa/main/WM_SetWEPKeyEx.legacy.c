/* WM_SetWEPKeyEx: WM_SetWEPKey with a key number (guess) as well. */
#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

#define WEP_KEY_SIZE 0x50

int WM_SetWEPKeyEx(int callback, int mode, int keyId, int key) {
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
        DC_StoreRange((void *)key, WEP_KEY_SIZE);
    }
    WMi_SetCallbackTable(WM_COMMAND_SET_WEP_KEY_EX, callback);
    result = WMi_SendCommand(WM_COMMAND_SET_WEP_KEY_EX, 3, mode, key, keyId);
    if (result == 0) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
