#include "ov004_wifi.h"

#define FRAME_COUNT (*(volatile u32 *)0x027ffc3c)

#define MAC_LENGTH 6
#define BUSY_RATIO_MAX 100
#define ALL_CHANNELS_MEASURED 24

extern void OS_GetMacAddress(u8 *dst);

static inline u32 GetFrameCount(void) {
    return FRAME_COUNT;
}

/* Starts to look for the quietest channel. */
BOOL Ov004_StartWhChannelSearch(void) {
    u8 mac[MAC_LENGTH];
    int result;

    OS_GetMacAddress(mac);
    gOv004_WhWork->channelSeed = GetFrameCount() + *(u16 *)&mac[0] + *(u16 *)&mac[2] + *(u16 *)&mac[4];
    gOv004_WhWork->channelSeed = gOv004_WhWork->channelSeed * 0x10dcd + 0x3039;
    gOv004_WhWork->chosenChannel = 0;
    gOv004_WhWork->lowestLoad = BUSY_RATIO_MAX + 1;
    Ov004_SetWhState(RADIO_WAITING);
    result = Ov004_MeasureNextWhChannel(1);
    if (result == ALL_CHANNELS_MEASURED) {
        Ov004_SetWhError(ALL_CHANNELS_MEASURED);
        Ov004_SetWhState(RADIO_FAILED);
        return FALSE;
    }
    if (result == RADIO_ACCEPTED) {
        return TRUE;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(RADIO_FAILED);
    return FALSE;
}
