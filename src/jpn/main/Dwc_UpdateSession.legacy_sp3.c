/* Dwc_UpdateSession: one step of all that goes on online; the game calls it again and again. */
#include "../game/dwc_session.h"
#include "../game/datagrams.h"

/* From Gs_PollAvailability; 0: no answer yet. SERVER_GO_ON also comes if there was no socket or no
 * answer in time. The last two come from two bits of the answer. */
enum { SERVER_GO_ON = 1, SERVER_REFUSED_BIT_0, SERVER_REFUSED_BIT_1 };

extern int Dwc_HandleLinkLoss(void);
extern void Dwc_HandleBuddyMessage(GpConnection **gp, GpMessage *message, int unused);
extern void Dwc_HandleGpError(GpConnection **gp, GpError *error, int unused);
extern int Dwc_CheckGpResult(int result);
extern void func_0204666c(void);
extern void DwcLogin_FailLogin(int error, int detail);
extern void DwcLogin_UpdateLogin(void);
extern void DwcLogin_StartLogin(void);
struct GpStatusEvent;
extern void DwcFriends_NotifyBuddyStatus(GpConnection **gp, struct GpStatusEvent *event);
extern void DwcFriends_HandleBuddyRequest(GpConnection **gp, void *event);
extern void DwcFriends_UpdateFriends(void);
extern void DwcMatch_UpdateMatch(int runMatchLogic);
extern void DwcData_UpdateTransfers(void);
extern int Gs_PollAvailability(void);
extern int Gp_SetCallback(GpConnection **gp, int event, int callback, int arg);
extern int Gp_InitConnection(GpConnection **gp, int productId, int unk2);
extern void GsReport_StopReporting(GsReport *report);

void Dwc_UpdateSession(void) {
    if (Dwc_HandleLinkLoss() != 0) {
        func_0204666c();
    }
    if (gDwcControl == 0) {
        return;
    }
    if (gDwcControl->state == DWC_SESSION_IDLE) {
        return;
    }
    if (Dwc_HasError() != 0) {
        return;
    }
    switch (gDwcControl->state) {
    case DWC_SESSION_CHECKING_SERVER:
        switch (Gs_PollAvailability()) {
        case SERVER_GO_ON:
            if (Dwc_CheckGpResult(
                    Gp_InitConnection(&gDwcControl->gp, gDwcControl->login.productId, 0)) != 0) {
                return;
            }
            if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->gp, GP_EVENT_ERROR,
                                                 (int)Dwc_HandleGpError, 0)) != 0) {
                return;
            }
            if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->gp, GP_EVENT_MESSAGE,
                                                 (int)Dwc_HandleBuddyMessage, 0)) != 0) {
                return;
            }
            if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->gp, GP_EVENT_BUDDY_REQUEST,
                                                 (int)DwcFriends_HandleBuddyRequest, 0)) != 0) {
                return;
            }
            if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->gp, GP_EVENT_STATUS,
                                                 (int)DwcFriends_NotifyBuddyStatus, 0)) != 0) {
                return;
            }
            Dwc_SetSessionState(DWC_SESSION_LOGGING_IN);
            DwcLogin_StartLogin();
            break;
        case SERVER_REFUSED_BIT_0:
            DwcLogin_FailLogin(3, -20110);
            return;
        case SERVER_REFUSED_BIT_1:
            DwcLogin_FailLogin(4, -20101);
            return;
        }
        break;
    case DWC_SESSION_LOGGING_IN:
        DwcLogin_UpdateLogin();
        break;
    case DWC_SESSION_ONLINE:
    case DWC_SESSION_UPDATING_FRIENDS:
        DwcFriends_UpdateFriends();
        DwcMatch_UpdateMatch(0);
        break;
    case DWC_SESSION_MATCHING:
        DwcMatch_UpdateMatch(1);
        DwcFriends_UpdateFriends();
        break;
    case DWC_SESSION_MATCHED:
        DwcData_UpdateTransfers();
        DwcFriends_UpdateFriends();
        if (gDwcControl->match.type == DWC_MATCH_HOST
            || gDwcControl->match.type == DWC_MATCH_JOIN) {
            DwcMatch_UpdateMatch(1);
        } else if (gDwcControl->socket != 0) {
            DwcMatch_UpdateMatch(0);
        }
        break;
    }
    if (gDwcControl->match.isReportOver != 1) {
        return;
    }
    if (gDwcControl->match.report != 0) {
        GsReport_StopReporting(gDwcControl->match.report);
        gDwcControl->match.report = 0;
    }
    gDwcControl->match.isReportOver = 0;
}
