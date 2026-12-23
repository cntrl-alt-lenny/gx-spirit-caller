/* RtcSendPxiCommand: StyleA -> helper(5, (a0<<8)&0x7f00, 0) >= 0. */
#include <nitro/pxi.h>

int RtcSendPxiCommand(int a0) {
    return PXI_SendWordByFifo(5, (a0 << 8) & 0x7f00, 0) >= 0;
}
