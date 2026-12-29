#include "game/buddy_events.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

extern int Gp_GetBuddyStatus(GpConnection **connection, int index, GpBuddyStatus *out);

/* Fetch status by local GP buddy index. Pass the saved friend-list index to the callback. */
void DwcFriends_NotifyBuddyStatus(GpConnection **gp, void *reply, void *user) {
    GpStatusReply *event = reply;
    GpBuddyStatus status;
    int index;

    if (gDwcFriends->statusCallback == 0) {
        return;
    }
    index = DwcFriends_FindFriendIndex(event->profileId);
    if (index == -1) {
        return;
    }
    Gp_GetBuddyStatus(gp, event->index, &status);
    gDwcFriends->statusCallback(index, (unsigned char)status.status, status.location,
        gDwcFriends->statusArg);
}
