#include "../game/clock_read.h"
#include <nitro/pxi.h>

int RtcSendPxiCommand(int command) {
    return PXI_SendWordByFifo(5, (command << 8) & 0x7f00, 0) >= 0;
}
