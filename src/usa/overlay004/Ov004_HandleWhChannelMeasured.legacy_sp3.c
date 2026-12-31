#include "../game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_HandleWhChannelMeasured(WmEvent *event) {
    WmMeasureEvent *reading = &event->measure;
    u16 channel;
    int ret;

    if (reading->error != 0) {
        Ov004_SetWhError(reading->error);
        Ov004_SetWhState(9);
        return;
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhBusyRatioText, reading->channel, reading->load);
    }
    channel = reading->channel;
    if (gOv004_WhWork->lowestLoad > reading->load) {
        gOv004_WhWork->lowestLoad = reading->load;
        gOv004_WhWork->bestChannelMask = 1 << (channel - 1);
    } else {
        if (gOv004_WhWork->lowestLoad == reading->load) {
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
