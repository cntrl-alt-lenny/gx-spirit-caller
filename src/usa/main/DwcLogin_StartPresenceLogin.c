/* DwcLogin_StartPresenceLogin: log in to the presence server with a login ID it knows. This is the
 * DwcAuthCallback of DwcLogin_StartAuthentication. */
#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

void DwcLogin_StartPresenceLogin(char *authToken, char *challenge, int unused) {
    DwcLogin_ConnectToPresence(authToken, challenge, DwcLogin_HandleGpConnect,
                               DWC_LOGIN_CONNECTING);
}
