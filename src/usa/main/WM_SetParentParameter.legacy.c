#include "../game/wm_operations.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

#include "../game/wireless_library.h"

int WM_SetParentParameter(WmCallback callback, WmParentParameter *parameter) {
    int result;
    int parentSize, childSize;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    if (parameter == 0) {
        return 6;
    }
    if (parameter->beaconInfoSize != 0) {
        if (parameter->beaconInfo == 0) {
            return 6;
        }
    }

    parentSize = parameter->parentPacketSize + (parameter->sharesKeys != 0 ? 0x2a : 0);
    if (parentSize > 0x200 ||
        (childSize = parameter->childPacketSize + (parameter->sharesKeys != 0 ? 0x6 : 0)) > 0x200) {
        return 6;
    }

    WmCheckParentParameter(parameter);
    WMi_SetCallbackTable(7, (int)callback);
    DC_StoreRange(parameter, 0x40);
    if (parameter->beaconInfoSize != 0) {
        DC_StoreRange(parameter->beaconInfo, parameter->beaconInfoSize);
    }
    result = WMi_SendCommand(7, 1, parameter);
    if (result == 0) {
        return 2;
    }
    return result;
}
