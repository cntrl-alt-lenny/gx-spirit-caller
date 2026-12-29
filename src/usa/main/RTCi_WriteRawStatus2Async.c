#include "../game/clock_read.h"

int RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}
