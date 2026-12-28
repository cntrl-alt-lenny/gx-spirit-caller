/* DwcMatch_HandleNatId: another console wants to connect; the server list passed on its number for the way
 * through the routers. Start with that. */
#include "../game/dwc_session.h"

enum { NO_COMMAND = 0xff };

extern void DwcMatch_SetState(int state);
extern int DwcMatch_StartPeerConnection(int side, unsigned int cookie, void *server);
extern int DwcMatch_CheckNatResult(int result);

void DwcMatch_HandleNatId(unsigned int cookie, void *user) {
    if (DWC_MATCH->state == DWC_MATCH_STATE_JOINED) {
        DwcMatch_SetState(DWC_MATCH_STATE_NAT);
    } else if (DWC_MATCH->state != DWC_MATCH_STATE_NAT
               && DWC_MATCH->state != DWC_MATCH_STATE_HOST_NAT) {
        return;
    }
    if (cookie == DWC_MATCH->natCookie) {
        DWC_MATCH->natRepeats++;
    } else {
        DWC_MATCH->natRepeats = 0;
        DWC_MATCH->natCookie = cookie;
    }
    DWC_MATCH->natTick = 0;
    if (DwcMatch_CheckNatResult(DwcMatch_StartPeerConnection(1, cookie, 0)) == 0) {
        DWC_MATCH->lastCommand = NO_COMMAND;
    }
}
