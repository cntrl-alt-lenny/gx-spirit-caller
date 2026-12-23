#include "ov004_setup_ui.h"
#include "ov004_setup_wh.h"

#define FRAME_COUNT (*(volatile u32 *)0x027ffc3c)

#define MAC_LENGTH 6
#define BUSY_RATIO_MAX 100
#define ALL_CHANNELS_MEASURED 24

extern void func_02093a20(u8 *mac);
/* Measures a channel, or the next that may be used. */
extern int func_ov004_021fc130(u16 channel);

static inline u32 GetFrameCount(void) {
    return FRAME_COUNT;
}

/* Starts to look for the quietest channel. */
BOOL func_ov004_021fc1d4(void) {
    u8 mac[MAC_LENGTH];
    int result;

    func_02093a20(mac);
    data_ov004_02293c68->random =
        GetFrameCount() + *(u16 *)&mac[0] + *(u16 *)&mac[2] + *(u16 *)&mac[4];
    data_ov004_02293c68->random = data_ov004_02293c68->random * 0x10dcd + 0x3039;
    data_ov004_02293c68->channel = 0;
    data_ov004_02293c68->busyRatio = BUSY_RATIO_MAX + 1;
    func_ov004_021fcc30(WH_STATE_BUSY);
    result = func_ov004_021fc130(1);
    if (result == ALL_CHANNELS_MEASURED) {
        func_ov004_021fcc10(ALL_CHANNELS_MEASURED);
        func_ov004_021fcc30(WH_STATE_ERROR);
        return FALSE;
    }
    if (result == WM_RESULT_OPERATING) {
        return TRUE;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(WH_STATE_ERROR);
    return FALSE;
}
