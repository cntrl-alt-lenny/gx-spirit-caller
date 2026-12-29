#include "game/buddy_events.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"

/* A player asks this one to be a friend: asks for the player's profile. */
void DwcFriends_HandleBuddyRequest(GpConnection **gp, void *reply, void *user) {
    GpRequestReply *req = reply;
    if (gDwcFriends->friends == 0) {
        return;
    }
    Gp_RequestProfile(gp, req->profileId, 0, 0, DwcFriends_HandleRequesterProfile, 0);
}
