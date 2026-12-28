#include <nitro/os_cache.h>
#include <nitro/wm.h>

#include "../game/wireless_library.h"

extern int WmCheckParentParameter(WmParentParameter *c);

int WM_SetParentParameter(WmCallback callback, WmParentParameter *c) {
    int r0;
    int x, y;

    r0 = WMi_CheckStateEx(1, 2);
    if (r0 != 0) {
        return r0;
    }
    if (c == 0) {
        return 6;
    }
    if (c->beaconInfoSize != 0) {
        if (c->beaconInfo == 0) {
            return 6;
        }
    }

    x = c->parentPacketSize + (c->sharesKeys != 0 ? 0x2a : 0);
    if (x > 0x200) {
        goto ret6;
    }
    y = c->childPacketSize + (c->sharesKeys != 0 ? 0x6 : 0);
    if (y <= 0x200) {
        goto cont;
    }
ret6:
    return 6;

cont:
    WmCheckParentParameter(c);
    WMi_SetCallbackTable(7, (int)callback);
    DC_StoreRange(c, 0x40);
    if (c->beaconInfoSize != 0) {
        DC_StoreRange(c->beaconInfo, c->beaconInfoSize);
    }
    r0 = WMi_SendCommand(7, 1, c);
    if (r0 == 0) {
        return 2;
    }
    return r0;
}
