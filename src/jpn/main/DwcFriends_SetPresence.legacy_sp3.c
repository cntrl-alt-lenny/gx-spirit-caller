#include "../game/buddy_profiles.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/buddy_service.h"

#include "../game/dwc_session.h"

int DwcFriends_SetPresence(int status, char *statusString, char *locationString) {
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    if (status == -1) {
        status = (*gDwcFriends->gp)->status;
    }
    if (statusString == 0) {
        statusString = (*gDwcFriends->gp)->statusString;
    }
    if (locationString == 0) {
        locationString = (*gDwcFriends->gp)->locationString;
    }
    return Gp_SetStatus(gDwcFriends->gp, status, statusString, locationString);
}
