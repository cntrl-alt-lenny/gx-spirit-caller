#include "../game/dwc_session.h"

int DwcAp_GetConnectFlags(DwcApWork *work) {
    return work->unkd0b == 1 ? 0xc0000 : 0x80000;
}
