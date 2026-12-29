/* Unknown error kinds map to zero. */

#include "../game/dwc_ap.h"

int DwcAp_GetCodeForErrorKind(int n) {
    switch (n) {
        case 1: return -9;
        case 0: return -10;
        case 2: return -8;
        case 3: return -7;
        default: return 0;
    }
}
