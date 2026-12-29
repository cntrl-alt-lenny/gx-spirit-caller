#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

typedef struct BuddyRequest {
    int id; /* +0x0 */
} BuddyRequest;

/* A player asks this one to be a friend: asks for the player's profile. */
void DwcFriends_HandleBuddyRequest(GpConnection **gp, void *reply, void *user) {
    BuddyRequest *req = reply;
    if (gDwcFriends->friends == 0) {
        return;
    }
    Gp_RequestProfile(gp, req->id, 0, 0, DwcFriends_HandleRequesterProfile, 0);
}
