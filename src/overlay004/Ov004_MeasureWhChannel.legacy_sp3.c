#include "ov004_wifi.h"

int Ov004_MeasureWhChannel(void (*a0)(ChannelReading *callback), int a1) {
    return WM_MeasureChannel(a0, 3, 0x11, a1, 0x1e);
}
