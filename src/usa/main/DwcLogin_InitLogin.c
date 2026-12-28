/* DwcLogin_InitLogin: set up the login part in the caller's memory. The callback is called when a
 * login has ended. */
#include "../game/dwc_session.h"
#include <nitro/mi.h>

void DwcLogin_InitLogin(DwcLoginWork *login, DwcUserData *userData, GpConnection **gp,
                        int productId, unsigned int gameCode, unsigned short *playerName,
                        DwcLoginCallback callback, int arg) {
    gDwcLogin = login;
    MI_CpuFill8(login, 0, sizeof(*login));

    gDwcLogin->gp = gp;
    gDwcLogin->state = DWC_LOGIN_IDLE;
    gDwcLogin->productId = productId;
    gDwcLogin->gameCode = gameCode;
    gDwcLogin->playerName = playerName;
    gDwcLogin->callback = callback;
    gDwcLogin->callbackArg = arg;
    gDwcLogin->userData = userData;
}
