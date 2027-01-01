#include "game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_HandleWhChannelMeasured(WmEvent *event) {
    WmMeasureEvent *reading = &event->measure;
    u16 channel;
    int ret;

    if (reading->error != 0) {
        Ov004_SetWhError(reading->error);
        Ov004_SetWhState(RADIO_FAILED);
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
    if (ret == ALL_CHANNELS_MEASURED) {
        Ov004_SetWhState(RADIO_MEASURED);
        return;
    }
    if (ret == RADIO_ACCEPTED) {
        return;
    }
    Ov004_SetWhState(RADIO_FAILED);
}
