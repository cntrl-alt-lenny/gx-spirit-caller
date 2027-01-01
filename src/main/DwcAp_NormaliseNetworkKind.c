/* From 3 on the kinds count again from 0. */
#include "game/dwc_ap_scan.h"

unsigned int DwcAp_NormaliseNetworkKind(unsigned int x) {
    if (x > 2) {
        return (x - 3) & 0xff;
    }
    return x;
}
