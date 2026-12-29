#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

int DwcAp_SelectModeFlags(DwcApWork *work) {
    return work->mode == 1 ? 0x30000 : 0x20000;
}
