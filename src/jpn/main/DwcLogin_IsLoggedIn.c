#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

int DwcLogin_IsLoggedIn(void) {
    DwcLoginWork *login = gDwcLogin;

    if (login && login->state == DWC_LOGIN_DONE) {
        return 1;
    }
    return 0;
}
