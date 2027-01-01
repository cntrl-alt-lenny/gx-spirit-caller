#include "game/clock_read.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

/* 1 if the command to the clock went out. */
int RtcSendPxiCommand(int command) {
    return PXI_SendWordByFifo(PXI_TAG_CLOCK, (command << 8) & 0x7f00, 0) >= 0;
}
