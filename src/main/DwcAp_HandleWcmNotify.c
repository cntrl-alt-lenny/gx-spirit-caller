/* DwcAp_HandleWcmNotify: if p->type==5 and p->result!=0, set work->connectFailure by p->reason
 * (13->1,15->2,17->3,else 4); if p->type==7, tail DwcAp_HandleFoundAccessPoint(p->accessPoint).
 * work = DwcAp_GetWorkBlock(0x10).
 */
#include "game/dwc_ap.h"
#include "game/dwc_ap_scan.h"
#include "game/dwc_session.h"

typedef struct {
    short type;   /* ldrsh [r4]    */
    short result;   /* ldrsh [r4,#2] */
    DwcApFound *accessPoint;   /* ldr   [r4,#4] */
    int   reason;   /* ldr   [r4,#8] */
} Obj_d524;

void DwcAp_HandleWcmNotify(void *event) {
    Obj_d524 *p = event;
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);
    if (p->type == 5) {
        if (p->result == 0) return;
        switch (p->reason) {
        case 0xd:  work->connectFailure = 1; break;
        case 0xf:  work->connectFailure = 2; break;
        case 0x11: work->connectFailure = 3; break;
        default:   work->connectFailure = 4; break;
        }
    } else if (p->type == 7) {
        DwcAp_HandleFoundAccessPoint(p->accessPoint);
    }
}
