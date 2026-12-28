#include "../game/dwc_session.h"

typedef struct {
    int id; /* +0x0 */
} Request;

extern void DwcFriends_HandleRequesterProfile(GpConnection **gp, GpProfileReply *profile,
                                              void *arg);

/* A player asks this one to be a friend: asks for the player's profile. */
void DwcFriends_HandleBuddyRequest(GpConnection **gp, Request *req) {
    if (gDwcFriends->friends == 0) {
        return;
    }
    Gp_RequestProfile(gp, req->id, 0, 0, DwcFriends_HandleRequesterProfile, 0);
}
