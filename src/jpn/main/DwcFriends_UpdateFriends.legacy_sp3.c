#include "../game/dwc_friends.h"
#include "../game/gs_data.h"
#include "../game/dwc_session.h"

extern int func_0204828c(void);

void DwcFriends_UpdateFriends(void) {
    if (gDwcFriends == 0) {
        return;
    }
    if (gDwcFriends->friends == 0) {
        return;
    }
    if (Dwc_HasError() != 0) {
        return;
    }

    if (func_0204828c() != 0 || GsData_HasSocket() != 0) {
        GsData_ReceiveReplies();
    }

    if (gDwcFriends->gp != 0 && *gDwcFriends->gp != 0) {
        if (DwcFriends_PollPresence() != 0) {
            return;
        }
        if (gDwcFriends->friends != 0 && gDwcFriends->phase != 3 &&
            gDwcFriends->pollCount > 7) {
            if (gDwcFriends->phase <= 1) {
                DwcFriends_ReconcileBuddyList(gDwcFriends->friends, gDwcFriends->friendCount);
            }
            if (gDwcFriends->checkedCount >= gDwcFriends->friendCount) {
                gDwcFriends->phase = 3;
                gDwcFriends->doneParts += 1;
            }
        }
    }

    if ((unsigned int)gDwcFriends->doneParts < 2) {
        return;
    }
    gDwcFriends->doneParts = 0;
    DwcFriends_FinishUpdate();
}
