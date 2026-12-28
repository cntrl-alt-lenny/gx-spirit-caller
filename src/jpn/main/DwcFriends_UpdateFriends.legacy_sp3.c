#include "../game/dwc_session.h"

extern int Dwc_HasError(void);
extern int func_0204828c(void);
extern int GsData_HasSocket(void);
extern int GsData_ReceiveReplies(void);
extern int DwcFriends_PollPresence(void);
extern void DwcFriends_ReconcileBuddyList(DwcRecord *entries, int count);
extern void DwcFriends_FinishUpdate(void);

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
