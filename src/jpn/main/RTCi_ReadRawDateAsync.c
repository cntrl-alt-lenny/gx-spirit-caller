#include "../game/clock_read.h"

int RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand(0x11);
}
