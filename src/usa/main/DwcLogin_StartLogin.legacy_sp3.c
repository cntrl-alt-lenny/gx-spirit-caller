#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

typedef void (*DwcAuthCallback)(char *authToken, char *challenge, int arg);

extern void DwcLogin_StartAuthentication(DwcAuthCallback callback, int arg);

void DwcLogin_StartLogin(void) {
    DwcLogin_StartAuthentication(DwcLogin_StartPresenceLogin, 0);
    gDwcLogin->state = DWC_LOGIN_AUTHENTICATING;
    gDwcLogin->isConnecting = 0;
}
