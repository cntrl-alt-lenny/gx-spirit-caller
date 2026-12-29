#include "../game/wm_operations.h"
#include <nitro/os_irq.h>

#include "../game/wireless_library.h"

/* The port callback of a parent that shares data: takes what a child sent, and does not wait for a
 * child that has gone. Both may complete a set, which is then sent. */
void WmDataSharingReceiveCallback_Parent(WmEvent *event) {
    WmDataSharing *sharing = (WmDataSharing *)event->port.arg;

    if (sharing == 0) {
        return;
    }
    if (event->port.error == WM_ERRCODE_SUCCESS) {
        switch (event->port.state) {
        case WM_STATECODE_PORT_RECV:
            WmDataSharingReceiveData(sharing, event->port.aid, event->port.data);
            WmDataSharingSendDataSet(sharing, 0);
            break;
        case WM_STATECODE_CONNECTED:
            WmDataSharingSendDataSet(sharing, 0);
            break;
        case WM_STATECODE_DISCONNECTED:
            case WM_STATECODE_DISCONNECTED_FROM_MYSELF: {
                unsigned short aid = event->port.aid;
                unsigned int mask = 1U << aid;
                int irq = OS_DisableIrq();
                unsigned short index = sharing->fillIndex;

                mask = ~mask;
                sharing->sets[index].aids &= mask;
                if (sharing->isDouble == 1) {
                    index = WM_NEXT_SHARED_SET(index);
                    sharing->sets[index].aids &= mask;
                }
                OS_RestoreIrq(irq);
                WmDataSharingSendDataSet(sharing, 0);
                if (sharing->isDouble == 1) {
                    WmDataSharingSendDataSet(sharing, 0);
                }
                break;
            }
        case WM_STATECODE_PORT_INIT:
            break;
        }
    } else {
        sharing->status = WM_SHARING_FAILED;
    }
}
