#include "ov004_setup_wh.h"

extern const char data_ov004_0220b448[];    /* "StartParent - new child (aid %x) connected\n" */
extern const char data_ov004_0220b474[];    /* "StartParent - child (aid %x) disconnected\n" */

/* WM_Disconnect */
extern int func_0209e91c(void *callback, u32 aid);
/* Starts the exchange of packets. */
extern BOOL func_ov004_021fc7c4(void);

/* The parent has started, or a child came or went. */
void func_ov004_021fc864(WMStartParentCallback *callback) {
    u16 aidBit = 1 << callback->aid;

    if (callback->errorCode != WM_RESULT_SUCCESS) {
        func_ov004_021fcc10(callback->errorCode);
        func_ov004_021fcc30(WH_STATE_ERROR);
        return;
    }
    switch (callback->state) {
    case WM_STATE_CONNECTED:
        if (data_ov004_02293c64) {
            data_ov004_02293c64(WH_TRACE_MASK, data_ov004_0220b448, callback->aid);
        }
        if (data_ov004_02293c68->acceptChild) {
            if (!data_ov004_02293c68->acceptChild(callback)) {
                int result = func_0209e91c(0, callback->aid);

                if (result != WM_RESULT_OPERATING) {
                    func_ov004_021fcc10(result);
                    func_ov004_021fcc30(WH_STATE_ERROR);
                }
                return;
            }
        }
        data_ov004_02293c68->connectedAids |= aidBit;
        return;
    case WM_STATE_DISCONNECTED:
        if (data_ov004_02293c64) {
            data_ov004_02293c64(WH_TRACE_MASK, data_ov004_0220b474, callback->aid);
        }
        data_ov004_02293c68->connectedAids &= ~aidBit;
        return;
    case WM_STATE_PARENT_START:
        if (!func_ov004_021fc7c4()) {
            func_ov004_021fcc30(WH_STATE_ERROR);
        }
        return;
    case WM_STATE_BEACON_SENT:
        return;
    default:
        if (data_ov004_02293c64) {
            data_ov004_02293c64(WH_TRACE_MASK, data_ov004_0220b3d0, callback->state);
        }
        return;
    }
}
