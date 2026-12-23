#include "ov004_wifi.h"

#define WH_DATA_PORT 13
#define WH_DATA_AIDS 7
#define WH_DATA_SIZE 0x44

extern const char data_ov004_0220b1b8[];    /* "DWCi_MOV_WH_StateInStartParentKeyShare failed\n" */

/* WM_StartDataSharing */
extern int WM_StartDataSharing(WMDataSharingInfo *info, u32 port, u32 aids, int size, BOOL doubled);
/* The exchange of packets has started: go on to what the mode asks for. */
void func_ov004_021fc408(WMStartMPCallback *callback) {
    if (callback->errorCode != WM_RESULT_SUCCESS) {
        func_ov004_021fc9b0(callback->errorCode);
        func_ov004_021fc9d0(WH_STATE_ERROR);
        return;
    }
    switch (callback->state) {
    case WM_STATE_MP_START:
        if (data_ov004_02293a08->mode == WH_MODE_KEY_SHARE_PARENT) {
            if (data_ov004_02293a08->state == WH_STATE_CONNECTED) {
                if (!func_ov004_021fc3c0()) {
                    if (data_ov004_02293a04) {
                        data_ov004_02293a04(WH_TRACE_MASK, data_ov004_0220b1b8);
                    }
                    func_ov004_021fc9d0(WH_STATE_ERROR);
                }
                return;
            }
            if (data_ov004_02293a08->state == WH_STATE_KEY_SHARING) {
                return;
            }
        } else if (data_ov004_02293a08->mode == WH_MODE_DATA_SHARE_PARENT) {
            int result = WM_StartDataSharing(&data_ov004_02293a08->dataSharing, WH_DATA_PORT, WH_DATA_AIDS,
                                       WH_DATA_SIZE, 1);

            if (result != WM_RESULT_SUCCESS) {
                func_ov004_021fc9b0(result);
                func_ov004_021fc9d0(WH_STATE_ERROR);
                return;
            }
            func_ov004_021fc9d0(WH_STATE_DATA_SHARING);
            return;
        }
        func_ov004_021fc9d0(WH_STATE_CONNECTED);
        break;
    case WM_STATE_MPEND_IND:
        break;
    case WM_STATE_MP_IND:
    case WM_STATE_MPACK_IND:
    default:
        if (data_ov004_02293a04) {
            data_ov004_02293a04(WH_TRACE_MASK, data_ov004_0220b170, callback->state);
        }
        break;
    }
}
