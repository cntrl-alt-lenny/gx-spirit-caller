#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

void *DwcLogin_GetUserData(void) {
    return gDwcLogin ? gDwcLogin->userData : 0;
}
