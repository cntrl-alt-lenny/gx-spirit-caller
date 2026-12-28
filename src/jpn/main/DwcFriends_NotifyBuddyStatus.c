#include "../game/dwc_session.h"

/* What the status event of the presence server brings. */
typedef struct GpStatusEvent {
    int profileId;
    int unk4;
    int buddyIndex; /* 0x08 */
} GpStatusEvent;

extern int DwcFriends_FindFriendIndex(int key);
extern int Gp_GetBuddyStatus(GpConnection **connection, int index, GpBuddyStatus *out);

/* Fetch status by local GP buddy index. Pass the saved friend-list index to the callback. */
void DwcFriends_NotifyBuddyStatus(GpConnection **gp, void *reply, void *user) {
    GpStatusEvent *event = reply;
    GpBuddyStatus status;
    int index;

    if (gDwcFriends->statusCallback == 0) {
        return;
    }
    index = DwcFriends_FindFriendIndex(event->profileId);
    if (index == -1) {
        return;
    }
    Gp_GetBuddyStatus(gp, event->buddyIndex, &status);
    gDwcFriends->statusCallback(index, (unsigned char)status.status, status.location,
        gDwcFriends->statusArg);
}
