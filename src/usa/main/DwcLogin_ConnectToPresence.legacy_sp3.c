/* DwcLogin_ConnectToPresence: log in to the presence server with what the authentication server
 * gave. If the request could be sent, the login gets the new state. */
#include "../game/dwc_session.h"
#include <nitro/os_time.h>
#include <runtime/string.h>

extern int DwcLogin_CheckGpResult(int result);

void DwcLogin_ConnectToPresence(char *authToken, char *challenge, GpLoginCallback callback,
                                int newState) {
    strcpy(gDwcLogin->authToken, authToken);
    strcpy(gDwcLogin->challenge, challenge);

    gDwcLogin->connectTick = OS_GetTick();
    gDwcLogin->isConnecting = 1;

    if (DwcLogin_CheckGpResult(Gp_ConnectWithTwoStrings(gDwcLogin->gp, gDwcLogin->authToken,
                                             gDwcLogin->challenge, 1, 0, callback, 0)) == 0) {
        gDwcLogin->state = newState;
    }
}
