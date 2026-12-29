#include "../game/dwc_session.h"

/* Dwc_InspectLoginIds: same callee twice with different second args.
 * Calls Dwc_InspectRecord(p, p+4) then Dwc_InspectRecord(p, p+0x10).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     add   r1, r4, #0x4
 *     bl    Dwc_InspectRecord
 *     mov   r0, r4
 *     add   r1, r4, #0x10
 *     bl    Dwc_InspectRecord
 *     ldmia sp!, {r4, pc}
 */

extern void Dwc_InspectRecord(DwcUserData *userData, DwcRecord *record);

void Dwc_InspectLoginIds(DwcUserData *userData) {
    Dwc_InspectRecord(userData, &userData->tempLoginId);
    Dwc_InspectRecord(userData, &userData->loginId);
}
