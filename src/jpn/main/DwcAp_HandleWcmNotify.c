/* DwcAp_HandleWcmNotify: if p->type==5 and p->result!=0, set work->connectFailure by p->detail
 * (13->1,15->2,17->3,else 4); if p->type==7, tail DwcAp_HandleFoundAccessPoint(p->accessPoint).
 * work = DwcAp_GetWorkBlock(0x10).
 */
#include "game/wcm_event.h"
#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

void DwcAp_HandleWcmNotify(void *event) {
    WcmNotification *p = event;
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);
    if (p->type == 5) {
        if (p->result == 0) {
            return;
        }
        switch (p->detail) {
        case 0xd:
            work->connectFailure = 1;
            break;
        case 0xf:
            work->connectFailure = 2;
            break;
        case 0x11:
            work->connectFailure = 3;
            break;
        default:
            work->connectFailure = 4;
            break;
        }
    } else if (p->type == 7) {
        DwcAp_HandleFoundAccessPoint(p->accessPoint);
    }
}
