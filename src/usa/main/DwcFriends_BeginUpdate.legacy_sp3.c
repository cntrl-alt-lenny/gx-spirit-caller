/* DwcFriends_BeginUpdate: keep the three callbacks with their arguments and start to bring the
 * saved friends and the server's list into line. One part counts as done from the
 * start, without saved friends both do. */
#include "../game/dwc_session.h"

void DwcFriends_BeginUpdate(char *unused0, char *unused1, DwcUpdateCallback callback, int arg,
                            DwcStatusCallback statusCallback, int statusArg,
                            DwcRemovedCallback removedCallback, int removedArg) {
    gDwcFriends->updateCallback = callback;
    gDwcFriends->updateArg = arg;
    gDwcFriends->statusCallback = statusCallback;
    gDwcFriends->statusArg = statusArg;
    gDwcFriends->removedCallback = removedCallback;
    gDwcFriends->removedArg = removedArg;
    gDwcFriends->isChanged = 0;
    gDwcFriends->phase = 0;
    gDwcFriends->doneParts = 0;
    gDwcFriends->checkedCount = 0;
    gDwcFriends->state = DWC_FRIENDS_UPDATING;
    if (gDwcFriends->friends == 0) {
        gDwcFriends->doneParts = gDwcFriends->doneParts + 1;
    }
    gDwcFriends->doneParts = gDwcFriends->doneParts + 1;
}
