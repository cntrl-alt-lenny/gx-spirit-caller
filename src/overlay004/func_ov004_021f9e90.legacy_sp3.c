/* func_ov004_021f9e90: start the wireless search. Allocates the work area,
 * starts the wireless library, waits until it is idle, fills in the scan
 * settings (with the owner's nickname in the network name) and begins
 * scanning. Returns 1 when the scan has started; frees the work area and
 * returns 0 otherwise. */

#include "ov004_wifi.h"

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nickname[10];
    u16 nicknameLength;
    u16 comment[26];
    u16 commentLength;
} OwnerInfo;

extern const u8 data_ov004_02209918[];
extern const ScanParam data_ov004_02209924;

extern u64 func_020930b0(void);
extern void func_020939a4(u8 *out);
extern u16 func_0209e308(void);
extern int func_0209e788(void *status);

int func_ov004_021f9e90(UsbApCallback callback) {
    OwnerInfo owner;

    data_ov004_02293c40 = func_ov004_021ff97c(sizeof(UsbApSearch), 0x20);
    data_ov004_02293c40->callback = callback;
    data_ov004_02293c40->scanStart = func_020930b0();

    if (func_0209f070(data_ov004_02293c40, func_ov004_021f9c94, 3) == 2) {
        do {
            func_0209e788(&data_ov004_02293c40->status);
        } while (data_ov004_02293c40->status.state != 2);

        data_ov004_02293c40->scan = data_ov004_02209924;
        data_ov004_02293c40->scan.scanBuf = data_ov004_02293c40->scanBuffer;
        data_ov004_02293c40->scan.maxChannelTime = func_0209e308();
        func_020939a4((u8 *)&owner);
        func_02094688(data_ov004_02209918, data_ov004_02293c40->scan.name.id, 8);
        data_ov004_02293c40->scan.name.searching = 1;
        func_02094688(owner.nickname, data_ov004_02293c40->scan.name.nickname,
                      owner.nicknameLength * 2);

        if (func_ov004_021f9e50()) {
            data_ov004_02293c40->task = func_ov004_02200b60(0, func_ov004_021f9874, 0, 0x78);
            return 1;
        }
    }

    func_ov004_021ff92c(&data_ov004_02293c40);
    return 0;
}
