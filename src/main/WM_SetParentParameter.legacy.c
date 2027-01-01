#include "game/wm_operations.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

#include "game/wireless_library.h"

/* What key sharing adds to the packets of each side. */
#define PARENT_KEY_DATA_SIZE 0x2a
#define CHILD_KEY_DATA_SIZE 0x6

/* Tells the other processor how this console shall be a parent. Checks that the packets of both
 * sides fit, with the keys if they are shared. */
int WM_SetParentParameter(WmCallback callback, WmParentParameter *parameter) {
    int result;
    int parentSize, childSize;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (parameter == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (parameter->beaconInfoSize != 0) {
        if (parameter->beaconInfo == 0) {
            return WM_ERRCODE_INVALID_PARAM;
        }
    }

    parentSize =
        parameter->parentPacketSize + (parameter->sharesKeys != 0 ? PARENT_KEY_DATA_SIZE : 0);
    if (parentSize > WM_MP_DATA_MAX ||
        (childSize = parameter->childPacketSize +
            (parameter->sharesKeys != 0 ? CHILD_KEY_DATA_SIZE : 0)) > WM_MP_DATA_MAX) {
        return WM_ERRCODE_INVALID_PARAM;
    }

    WmCheckParentParameter(parameter);
    WMi_SetCallbackTable(WM_COMMAND_SET_PARENT_PARAMETER, (int)callback);
    DC_StoreRange(parameter, 0x40);
    if (parameter->beaconInfoSize != 0) {
        DC_StoreRange(parameter->beaconInfo, parameter->beaconInfoSize);
    }
    result = WMi_SendCommand(WM_COMMAND_SET_PARENT_PARAMETER, 1, parameter);
    if (result == WM_ERRCODE_SUCCESS) {
        return WM_ERRCODE_OPERATING;
    }
    return result;
}
