#include "ov004_wifi.h"

#define FRAME_COUNT (*(volatile u32 *)0x027ffc3c)

#define MAC_LENGTH 6
#define BUSY_RATIO_MAX 100
#define ALL_CHANNELS_MEASURED 24

extern void func_02093a20(u8 *mac);

static inline u32 GetFrameCount(void) {
    return FRAME_COUNT;
}

/* Starts to look for the quietest channel. */
BOOL func_ov004_021fbf74(void) {
    u8 mac[MAC_LENGTH];
    int result;

    func_02093a20(mac);
    data_ov004_02293a08->random =
        GetFrameCount() + *(u16 *)&mac[0] + *(u16 *)&mac[2] + *(u16 *)&mac[4];
    data_ov004_02293a08->random = data_ov004_02293a08->random * 0x10dcd + 0x3039;
    data_ov004_02293a08->channel = 0;
    data_ov004_02293a08->busyRatio = BUSY_RATIO_MAX + 1;
    func_ov004_021fc9d0(WH_STATE_BUSY);
    result = func_ov004_021fbed0(1);
    if (result == ALL_CHANNELS_MEASURED) {
        func_ov004_021fc9b0(ALL_CHANNELS_MEASURED);
        func_ov004_021fc9d0(WH_STATE_ERROR);
        return FALSE;
    }
    if (result == WM_RESULT_OPERATING) {
        return TRUE;
    }
    func_ov004_021fc9b0(result);
    func_ov004_021fc9d0(WH_STATE_ERROR);
    return FALSE;
}
