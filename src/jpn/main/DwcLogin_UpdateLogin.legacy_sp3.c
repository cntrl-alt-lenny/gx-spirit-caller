#include "../game/buddy_profiles.h"
#include "../game/dwc_login.h"
#include "../game/dwc_status.h"
#include <nitro/os_time.h>

#include "../game/dwc_session.h"

extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

void DwcLogin_UpdateLogin(void) {
    unsigned long long diff;
    if (gDwcLogin == 0) {
        return;
    }
    if (Dwc_HasError() != 0) {
        return;
    }
    switch (gDwcLogin->state) {
    case DWC_LOGIN_AUTHENTICATING:
        DwcLogin_PollAuthentication();
        break;
    case DWC_LOGIN_CONNECTING:
    case DWC_LOGIN_FIRST_CONNECTING:
    case DWC_LOGIN_NAMING_PROFILE:
        if (gDwcLogin->gp != 0 && *gDwcLogin->gp != 0) {
            Gp_UpdateConnection(gDwcLogin->gp);
        }
        if (gDwcLogin->isConnecting != 0) {
            diff = (OS_GetTick() - gDwcLogin->connectTick) << 6;
            if (_ll_udiv(diff, 0x82ea) > 60000) {
                DwcLogin_FailLogin(6, -0xee8e);
                gDwcLogin->isConnecting = 0;
            }
        }
        break;
    case DWC_LOGIN_IDLE:
    case DWC_LOGIN_DONE:
        break;
    }
}
