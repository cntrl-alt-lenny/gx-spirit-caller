#include "ov004_wifi.h"

extern char gOv004_WhBusyRatioText[];

void Ov004_HandleWhChannelMeasured(ChannelReading *r) {
    u16 channel;
    int ret;

    if (r->error != 0) {
        Ov004_SetWhError(r->error);
        Ov004_SetWhState(9);
        return;
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhBusyRatioText, r->channel, r->load);
    }
    channel = r->channel;
    if (gOv004_WhWork->lowestLoad > r->load) {
        gOv004_WhWork->lowestLoad = r->load;
        gOv004_WhWork->bestChannelMask = 1 << (channel - 1);
    } else {
        if (gOv004_WhWork->lowestLoad == r->load) {
            gOv004_WhWork->bestChannelMask |= 1 << (channel - 1);
        }
    }
    ret = Ov004_MeasureNextWhChannel(channel + 1);
    if (ret == 0x18) {
        Ov004_SetWhState(7);
        return;
    }
    if (ret == 2) {
        return;
    }
    Ov004_SetWhState(9);
}
