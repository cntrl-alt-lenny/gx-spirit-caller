/* DwcFriends_GetBuddyStatus: what the presence server says about a friend. Return 0 if this console
 * is not logged in or the friend is not in the server's list. */
#include "../game/dwc_session.h"

extern int DwcLogin_IsLoggedIn(void);
extern void *DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(DwcUserData *userData, DwcRecord *friendRecord);
extern int Gp_GetBuddyIndex(GpConnection **gp, int profileId, int *index);
extern int Gp_GetBuddyStatus(GpConnection **gp, int index, GpBuddyStatus *status);

int DwcFriends_GetBuddyStatus(DwcRecord *friendRecord, GpBuddyStatus *status) {
    int buddyIndex = 0;
    int profileId;
    enum { FALSE, TRUE } isKnown;   /* the enum keeps the order of the original's two loads */

    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    profileId = DWC_GetGsProfileId(DwcLogin_GetUserData(), friendRecord);
    if (profileId > 0) {
        if (Gp_GetBuddyIndex(gDwcFriends->gp, profileId, &buddyIndex) != 0) {
            return 0;
        }
    }
    if (profileId <= 0 || buddyIndex == -1) {
        return 0;
    }
    if (Gp_GetBuddyStatus(gDwcFriends->gp, buddyIndex, status) != 0) {
        isKnown = FALSE;
    } else {
        isKnown = TRUE;
    }
    return isKnown;
}
