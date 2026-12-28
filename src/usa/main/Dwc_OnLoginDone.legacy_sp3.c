/* Dwc_OnLoginDone: the login has ended, with an error or with this player's profile ID. Tell the
 * game. */
#include "../game/dwc_session.h"

extern void DwcFriends_ResetCounterAndTick(void);

void Dwc_OnLoginDone(int error, int profileId, int unused) {
    DwcSession *session;
    DwcLoginCallback callback;

    if (error == 0) {
        gDwcControl->profileId = profileId;
        Dwc_SetSessionState(DWC_SESSION_ONLINE);
        DwcFriends_ResetCounterAndTick();
    } else {
        Dwc_SetSessionState(DWC_SESSION_IDLE);
    }
    session = gDwcControl;
    callback = session->loginCallback;
    if (callback == 0) {
        return;
    }
    callback(error, profileId, session->loginArg);
}
