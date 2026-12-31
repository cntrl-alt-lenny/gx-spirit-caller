#include "ov004_wifi.h"

/* Asks how busy a channel is; the callback gets the reading. */
int Ov004_MeasureWhChannel(void (*callback)(MeasureCallback *reading), int channel) {
    return WM_MeasureChannel((WmCallback)callback, 3, 0x11, channel, 0x1e);
}
