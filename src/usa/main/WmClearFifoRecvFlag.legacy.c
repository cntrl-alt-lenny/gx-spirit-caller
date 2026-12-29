#include "../game/wireless_library.h"

void WmClearFifoRecvFlag(void) {
    unsigned short *p = (unsigned short *)0x027fff96;
    if (*p & 1) {
        *p &= ~1;
    }
}
