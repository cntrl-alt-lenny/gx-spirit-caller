#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

void DwcLogin_FailLogin(int error, int detail) {
    if (gDwcLogin == 0) {
        return;
    }
    if (error == 0) {
        return;
    }
    Dwc_SetError(error, detail);
    if (gDwcLogin->callback != 0) {
        gDwcLogin->callback(error, 0, gDwcLogin->callbackArg);
    }
    DwcLogin_ClearFields04And30();
}
