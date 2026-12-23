/* func_ov004_021f9e90: start the wireless search. Allocates the work area,
 * starts the wireless library, waits until it is idle, fills in the scan
 * settings (with the owner's nickname in the network name) and begins
 * scanning. Returns 1 when the scan has started; frees the work area and
 * returns 0 otherwise. */

#include "ov004_wifi.h"
#include <nitro/os_time.h>
#include <nitro/wm_state.h>

extern const u8 data_ov004_02209918[];
extern const ScanParam data_ov004_02209924;

extern void OS_GetOwnerInfo(u8 *out);

int func_ov004_021f9e90(UsbApCallback callback) {
    OwnerInfo owner;

    data_ov004_02293c40 = func_ov004_021ff97c(sizeof(UsbApSearch), 0x20);
    data_ov004_02293c40->callback = callback;
    data_ov004_02293c40->scanStart = OS_GetTick();

    if (WM_Initialize(data_ov004_02293c40, func_ov004_021f9c94, 3) == 2) {
        do {
            WM_ReadStatus(&data_ov004_02293c40->status);
        } while (data_ov004_02293c40->status.state != 2);

        data_ov004_02293c40->scan = data_ov004_02209924;
        data_ov004_02293c40->scan.scanBuf = data_ov004_02293c40->scanBuffer;
        data_ov004_02293c40->scan.maxChannelTime = WM_GetDispersionScanPeriod();
        OS_GetOwnerInfo((u8 *)&owner);
        func_02094688(data_ov004_02209918, data_ov004_02293c40->scan.name.id, 8);
        data_ov004_02293c40->scan.name.searching = 1;
        func_02094688(owner.nickName, data_ov004_02293c40->scan.name.nickname,
                      owner.nickNameLength * 2);

        if (func_ov004_021f9e50()) {
            data_ov004_02293c40->task = func_ov004_02200b60(0, func_ov004_021f9874, 0, 0x78);
            return 1;
        }
    }

    func_ov004_021ff92c(&data_ov004_02293c40);
    return 0;
}
