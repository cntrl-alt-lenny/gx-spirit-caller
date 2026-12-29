#include "../game/clock_read.h"

int RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
