/* func_ov004_021f9c30: start the wireless search. Allocates the work area,
 * starts the wireless library, waits until it is idle, fills in the scan
 * settings (with the owner's nickname in the network name) and begins
 * scanning. Returns 1 when the scan has started; frees the work area and
 * returns 0 otherwise. */

#include "ov004_wifi.h"

extern const u8 data_ov004_022096b8[];
extern const ScanParam data_ov004_022096c4;

extern u64 func_02092fc8(void);
extern void func_020938b0(u8 *out);
extern u16 func_0209e214(void);
extern int func_0209e694(void *status);

int func_ov004_021f9c30(UsbApCallback callback) {
    OwnerInfo owner;

    data_ov004_022939e0 = func_ov004_021ff71c(sizeof(UsbApSearch), 0x20);
    data_ov004_022939e0->callback = callback;
    data_ov004_022939e0->scanStart = func_02092fc8();

    if (func_0209ef7c(data_ov004_022939e0, func_ov004_021f9a34, 3) == 2) {
        do {
            func_0209e694(&data_ov004_022939e0->status);
        } while (data_ov004_022939e0->status.state != 2);

        data_ov004_022939e0->scan = data_ov004_022096c4;
        data_ov004_022939e0->scan.scanBuf = data_ov004_022939e0->scanBuffer;
        data_ov004_022939e0->scan.maxChannelTime = func_0209e214();
        func_020938b0((u8 *)&owner);
        func_02094688(data_ov004_022096b8, data_ov004_022939e0->scan.name.id, 8);
        data_ov004_022939e0->scan.name.searching = 1;
        func_02094688(owner.nickName, data_ov004_022939e0->scan.name.nickname,
                      owner.nickNameLength * 2);

        if (func_ov004_021f9bf0()) {
            data_ov004_022939e0->task = func_ov004_02200900(0, func_ov004_021f9614, 0, 0x78);
            return 1;
        }
    }

    func_ov004_021ff6cc(&data_ov004_022939e0);
    return 0;
}
