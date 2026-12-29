#include "../game/wm_operations.h"
#include <nitro/mi.h>
#include <nitro/wm_state.h>

#include "../game/wireless_library.h"

/* The port callback of a child that shares data: keeps the set that the parent sent. */
void WmDataSharingReceiveCallback_Child(WmEvent *event) {
    WmDataSharing *sharing = (WmDataSharing *)event->port.arg;

    if (sharing == 0) {
        return;
    }
    if (event->port.error == WM_ERRCODE_SUCCESS) {
        switch (event->port.state) {
        case WM_STATECODE_CONNECTED:
            break;
        case WM_STATECODE_DISCONNECTED:
            break;
            case WM_STATECODE_PORT_RECV: {
                unsigned int size;
                unsigned int aids;
                unsigned short *data;

                data = event->port.data;
                size = event->port.length;
                aids = *data;
                int aid = WM_GetAID();

                if (size != sharing->setSize) {
                    if (size > sizeof(WmSharedSet)) {
                        size = sizeof(WmSharedSet);
                    }
                }
                if (size < 4) {
                    return;
                }
                if (!(aids & (1 << aid))) {
                    return;
                }
                MIi_CpuCopy16(data, &sharing->sets[sharing->fillIndex], size);
                sharing->sequences[sharing->fillIndex] = event->port.sequence >> 1;
                sharing->fillIndex = WM_NEXT_SHARED_SET(sharing->fillIndex);
                break;
            }
        case WM_STATECODE_PORT_INIT:
            break;
        case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
            break;
        }
    } else {
        sharing->status = WM_SHARING_FAILED;
    }
}
