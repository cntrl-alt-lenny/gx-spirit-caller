#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

/* Puts the login back to DWC_LOGIN_IDLE and stops its wait for the presence server. */
void DwcLogin_ClearFields04And30(void) {
    if (gDwcLogin) {
        gDwcLogin->state = DWC_LOGIN_IDLE;
        gDwcLogin->isConnecting = 0;
    }
}
