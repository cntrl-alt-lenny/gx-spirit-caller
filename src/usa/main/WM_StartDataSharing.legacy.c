/* WM_StartDataSharing: begins to share `stride` bytes from this console and each console in `aids`
 * over a port. The parent starts by sending one empty set, or two when `isDouble`. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/wm.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;

extern void WmDataSharingReceiveCallback_Child(WmEvent *event);
extern void WmDataSharingReceiveCallback_Parent(WmEvent *event);
extern unsigned char Math_CountSetBits(unsigned int x);

int WM_StartDataSharing(WmDataSharing *sharing, unsigned int port, unsigned int aids, int stride,
    int isDouble) {
    int ownAid;
    int readyAids = 1;
    int result;
    int i;
    int count;
    u16 allAids;

    result = WMi_CheckStateEx(2, WM_STATE_PARENT_MP, WM_STATE_CHILD_MP);
    if (result != 0) {
        return result;
    }
    if (sharing == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (port >= WM_PORT_COUNT) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (aids == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    ownAid = WM_GetAID();
    if (ownAid == 0) {
        readyAids = WMi_GetMPReadyAIDs();
    }
    MIi_CpuClearFast(0, sharing, sizeof(WmDataSharing));
    sharing->fillIndex = 0;
    sharing->sentIndex = 0;
    sharing->readIndex = 0;
    sharing->stride = stride;
    sharing->port = port;
    sharing->aids = 0;
    sharing->isDouble = isDouble != 0;
    allAids = (u16)(aids | (1 << ownAid));
    sharing->aids = allAids;
    count = Math_CountSetBits(allAids);
    sharing->count = count;
    sharing->setSize = stride * count;
    if (sharing->setSize > sizeof(sharing->sets[0].data)) {
        sharing->aids = 0;
        return WM_ERRCODE_INVALID_PARAM;
    }
    sharing->setSize += 4;      /* the two halfwords before the data */
    sharing->status = WM_SHARING_RUNNING;
    if (ownAid == 0) {
        for (i = 0; i < WM_SHARED_SET_COUNT; i++) {
            sharing->sets[i].aids = sharing->aids & (readyAids | 1);
        }
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Parent, (int)sharing);
        for (i = 0; i < (sharing->isDouble == 1 ? 2 : 1); i++) {
            u16 receivers;

            sharing->fillIndex = WM_NEXT_SHARED_SET(sharing->fillIndex);
            receivers = sharing->aids & readyAids;
            result = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, sharing,
                &sharing->sets[i], sharing->setSize, receivers, sharing->port, 1);
            if (result == WM_ERRCODE_NO_CHILD) {
                sharing->sequences[i] = WM_NO_SEQUENCE;
                sharing->sentIndex = WM_NEXT_SHARED_SET(sharing->sentIndex);
            } else if (result != WM_ERRCODE_SUCCESS && result != WM_ERRCODE_OPERATING) {
                sharing->status = WM_SHARING_FAILED;
                return WM_ERRCODE_FAILED;
            }
        }
    } else {
        sharing->sentIndex = WM_SHARED_SET_COUNT - 1;
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Child, (int)sharing);
    }
    return WM_ERRCODE_SUCCESS;
}
