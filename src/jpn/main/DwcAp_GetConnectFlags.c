#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"
#include "../game/library_objects.h"

/* Preparing a key sets this flag. A connection retry can clear it. */
int DwcAp_GetConnectFlags(DwcApWork *work) {
    return work->useConnectOption40000 == 1 ? (WCM_OPTION_SET_UNK40000 | WCM_OPTION_UNK40000)
                             : WCM_OPTION_SET_UNK40000;
}
