/* DwcLogin_StartPresenceLogin: log in to the presence server with a login ID it knows. This is the
 * DwcAuthCallback of DwcLogin_StartAuthentication. */
#include "../game/dwc_session.h"

extern void DwcLogin_ConnectToPresence(char *authToken, char *challenge, GpLoginCallback callback,
                                       int newState);
extern void DwcLogin_HandleGpConnect(GpConnection **gp, GpLoginReply *reply, void *arg);

void DwcLogin_StartPresenceLogin(char *authToken, char *challenge, int unused) {
    DwcLogin_ConnectToPresence(authToken, challenge, DwcLogin_HandleGpConnect,
                               DWC_LOGIN_CONNECTING);
}
