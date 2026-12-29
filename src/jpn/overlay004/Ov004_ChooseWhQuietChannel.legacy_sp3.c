#include "../game/ov004_strings.h"
#include "ov004_wifi.h"

u16 Ov004_ChooseWhQuietChannel(void) {
    if (gOv004_WhWork->phase != 7) {
        OS_HaltForever();
    }
    Ov004_SetWhState(1);
    gOv004_WhWork->chosenChannel = Ov004_PickWhChannel(gOv004_WhWork->bestChannelMask);
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhChannelText, gOv004_WhWork->chosenChannel);
    }
    return gOv004_WhWork->chosenChannel;
}
