/* DwcLogin_HandleGpConnect: the presence server answered the login. With a known login ID the
 * player is in, if the profile is the right one; with a new one the profile must be looked at
 * first. */
#include "../game/dwc_connections.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/status_text.h"
#include "../game/dwc_session.h"

enum { DETAIL_WRONG_PROFILE = -60000 };

extern int DwcMatch_InitServerReporting(int profileId);

void DwcLogin_HandleGpConnect(GpConnection **gp, GpLoginReply *reply, void *arg) {
    gDwcLogin->isConnecting = 0;
    if (reply->result == 0) {
        if (gDwcLogin->state == DWC_LOGIN_CONNECTING) {
            if (gDwcLogin->userData->profileId == reply->profileId) {
                gDwcLogin->state = DWC_LOGIN_DONE;
                if (DwcLogin_CheckGpResult(
                        DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcLoginEmptyStatusText, 0))) {
                    return;
                }
                gDwcLogin->callback(0, reply->profileId, gDwcLogin->callbackArg);
                if (Dwc_OpenPeerSocket()) {
                    return;
                }
                if (DwcMatch_InitServerReporting(reply->profileId)) {
                    return;
                }
            } else {
                DwcLogin_FailLogin(DWC_ERROR_NETWORK, DETAIL_WRONG_PROFILE);
            }
        } else if (gDwcLogin->state == DWC_LOGIN_FIRST_CONNECTING) {
            if (DwcLogin_CheckGpResult(Gp_RequestProfile(gp, reply->profileId, 0, 0,
                                                         DwcLogin_HandleProfileReply, 0))) {
                return;
            }
        }
    } else {
        DwcLogin_CheckGpResult(reply->result);
    }
}
