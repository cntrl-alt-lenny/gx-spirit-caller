#include "../game/wireless_library.h"

#include <nitro/wm.h>
#include <nitro/wm_state.h>

extern void WmDataSharingReceiveCallback_Parent(WmEvent *event);
extern void WmDataSharingReceiveCallback_Child(WmEvent *event);

/* Tells how the sending of a set went. The event is dropped when the port shares no data any more,
 * or shares it in another WmDataSharing. */
void WmDataSharingSetDataCallback(WmEvent *event) {
    WmWork *work = WMi_GetSystemWork();
    WmCallback callback = work->portCallbacks[event->sent.port];
    WmDataSharing *sharing = (WmDataSharing *)work->portArgs[event->sent.port];
    int aid;

    if (callback != WmDataSharingReceiveCallback_Parent &&
        callback != WmDataSharingReceiveCallback_Child) {
        return;
    }
    if (sharing == 0) {
        return;
    }
    if (sharing != event->sent.arg) {
        return;
    }
    aid = WM_GetAID();
    if (event->sent.error == WM_ERRCODE_SUCCESS) {
        if (aid != 0) {
            return;
        }
        sharing->sequences[sharing->sentIndex] = event->sent.sequence >> 1;
        sharing->sentIndex = WM_NEXT_SHARED_SET(sharing->sentIndex);
    } else if (event->sent.error == WM_ERRCODE_SEND_QUEUE_FULL) {
        if (aid != 0) {
            sharing->sentIndex = (sharing->sentIndex + 3) & 3; /* back to the set before */
        }
        sharing->status = WM_SHARING_SEND_AGAIN;
    } else {
        sharing->status = WM_SHARING_FAILED;
    }
}
