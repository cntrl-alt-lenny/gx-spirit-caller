#include "ov004_setup_wh.h"

#define WH_DATA_PORT 13
#define WH_DATA_AIDS 7
#define WH_DATA_SIZE 0x44

extern const char data_ov004_0220b418[];    /* "DWCi_MOV_WH_StateInStartParentKeyShare failed\n" */

/* WM_StartDataSharing */
extern int func_020a037c(WMDataSharingInfo *info, u32 port, u32 aids, int size, BOOL doubled);
/* Starts key sharing as the parent. */
extern BOOL func_ov004_021fc620(void);

/* The exchange of packets has started: go on to what the mode asks for. */
void func_ov004_021fc668(WMStartMPCallback *callback) {
    if (callback->errorCode != WM_RESULT_SUCCESS) {
        func_ov004_021fcc10(callback->errorCode);
        func_ov004_021fcc30(WH_STATE_ERROR);
        return;
    }
    switch (callback->state) {
    case WM_STATE_MP_START:
        if (data_ov004_02293c68->mode == WH_MODE_KEY_SHARE_PARENT) {
            if (data_ov004_02293c68->state == WH_STATE_CONNECTED) {
                if (!func_ov004_021fc620()) {
                    if (data_ov004_02293c64) {
                        data_ov004_02293c64(WH_TRACE_MASK, data_ov004_0220b418);
                    }
                    func_ov004_021fcc30(WH_STATE_ERROR);
                }
                return;
            }
            if (data_ov004_02293c68->state == WH_STATE_KEY_SHARING) {
                return;
            }
        } else if (data_ov004_02293c68->mode == WH_MODE_DATA_SHARE_PARENT) {
            int result = func_020a037c(&data_ov004_02293c68->dataSharing, WH_DATA_PORT, WH_DATA_AIDS,
                                       WH_DATA_SIZE, 1);

            if (result != WM_RESULT_SUCCESS) {
                func_ov004_021fcc10(result);
                func_ov004_021fcc30(WH_STATE_ERROR);
                return;
            }
            func_ov004_021fcc30(WH_STATE_DATA_SHARING);
            return;
        }
        func_ov004_021fcc30(WH_STATE_CONNECTED);
        break;
    case WM_STATE_MPEND_IND:
        break;
    case WM_STATE_MP_IND:
    case WM_STATE_MPACK_IND:
    default:
        if (data_ov004_02293c64) {
            data_ov004_02293c64(WH_TRACE_MASK, data_ov004_0220b3d0, callback->state);
        }
        break;
    }
}
