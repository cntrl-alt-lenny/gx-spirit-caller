/* DwcAp_RecordSelectedKind: stores the kind of the network that is being tried and returns 0x10. */
#include "../game/dwc_session.h"

extern void DwcAp_StoreSelectedKind(unsigned int kind);

int DwcAp_RecordSelectedKind(DwcApWork *work) {
    DwcAp_StoreSelectedKind(work->networkKind);
    return 0x10;
}
