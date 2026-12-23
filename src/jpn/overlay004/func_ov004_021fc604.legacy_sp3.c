#include "ov004_wifi.h"

extern const char data_ov004_0220b1e8[];    /* "StartParent - new child (aid %x) connected\n" */
extern const char data_ov004_0220b214[];    /* "StartParent - child (aid %x) disconnected\n" */

/* The parent has started, or a child came or went. */
void func_ov004_021fc604(WMStartParentCallback *callback) {
    u16 aidBit = 1 << callback->aid;

    if (callback->errorCode != WM_RESULT_SUCCESS) {
        func_ov004_021fc9b0(callback->errorCode);
        func_ov004_021fc9d0(WH_STATE_ERROR);
        return;
    }
    switch (callback->state) {
    case WM_STATE_CONNECTED:
        if (data_ov004_02293a04) {
            data_ov004_02293a04(WH_TRACE_MASK, data_ov004_0220b1e8, callback->aid);
        }
        if (data_ov004_02293a08->acceptChild) {
            if (!data_ov004_02293a08->acceptChild(callback)) {
                int result = WM_Disconnect(0, callback->aid);

                if (result != WM_RESULT_OPERATING) {
                    func_ov004_021fc9b0(result);
                    func_ov004_021fc9d0(WH_STATE_ERROR);
                }
                return;
            }
        }
        data_ov004_02293a08->connectedAids |= aidBit;
        return;
    case WM_STATE_DISCONNECTED:
        if (data_ov004_02293a04) {
            data_ov004_02293a04(WH_TRACE_MASK, data_ov004_0220b214, callback->aid);
        }
        data_ov004_02293a08->connectedAids &= ~aidBit;
        return;
    case WM_STATE_PARENT_START:
        if (!func_ov004_021fc564()) {
            func_ov004_021fc9d0(WH_STATE_ERROR);
        }
        return;
    case WM_STATE_BEACON_SENT:
        return;
    default:
        if (data_ov004_02293a04) {
            data_ov004_02293a04(WH_TRACE_MASK, data_ov004_0220b170, callback->state);
        }
        return;
    }
}
