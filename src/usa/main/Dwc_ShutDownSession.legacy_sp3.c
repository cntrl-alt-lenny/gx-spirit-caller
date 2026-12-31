#include "../game/buddy_profiles.h"
#include "../game/dwc_data.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/dwc_peers.h"
#include "../game/gs_data.h"
#include "../game/nat_session.h"
#include "../game/peer_socket.h"
#include "../game/dwc_session.h"
#include "../game/datagrams.h"

extern void GsBrowser_FreeBrowser(struct GsBrowser *browser);

/* Ends everything the session has open, and the session itself. */
void Dwc_ShutDownSession(void) {
    if (gDwcControl == 0) {
        return;
    }

    if (gDwcControl->match.report != 0) {
        GsReport_StopReporting(gDwcControl->match.report);
        gDwcControl->match.report = 0;
    }

    gDwcControl->match.stopReportingRequested = 0;
    if (gDwcControl->match.browser != 0) {
        GsBrowser_FreeBrowser(gDwcControl->match.browser);
        gDwcControl->match.browser = 0;
    }

    GsNat_FreeNegotiations();
    GsData_CloseConnection();

    if (gDwcControl->gp != 0) {
        Gp_SetCallback(&gDwcControl->gp, GP_CALLBACK_ERROR, 0, 0);
        Gp_SetCallback(&gDwcControl->gp, GP_CALLBACK_BUDDY_MESSAGE, 0, 0);
        Gp_SetCallback(&gDwcControl->gp, GP_CALLBACK_BUDDY_REQUEST, 0, 0);
        Gp_SetCallback(&gDwcControl->gp, GP_CALLBACK_BUDDY_STATUS, 0, 0);
        Gp_UpdateConnection(&gDwcControl->gp);
        Gp_DestroyConnection(&gDwcControl->gp);
        gDwcControl->gp = 0;
    }

    DwcLogin_ReleaseWork();
    DwcFriends_DetachWork();
    DwcMatch_ReleaseWork();
    DwcData_ClearWorkPointer();

    if (gDwcControl->socket != 0) {
        Gt2_CloseSocket(gDwcControl->socket);
        gDwcControl->socket = 0;
    }

    gDwcControl = 0;
}
