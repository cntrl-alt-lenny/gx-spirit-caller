/* DwcFriends_HandleAuthorisationNotice: if the message is the fixed text with which a player
 * accepts this one as a friend, ask for the player's profile and return 1. */
#include "../game/dwc_session.h"
#include <runtime/string_compare.h>

/* "I have authorized your request to add me to your list", in words */
extern unsigned int gDwcFriendAuthorisedText[14];

extern void DwcFriends_HandleAuthorisedProfile(GpConnection **gp, GpProfileReply *profile,
                                               void *arg);

int DwcFriends_HandleAuthorisationNotice(GpConnection **gp, GpMessage *message, int unused) {
    if (strcmp((unsigned char *)message->text, (unsigned char *)gDwcFriendAuthorisedText) != 0) {
        return 0;
    }
    Gp_RequestProfile(gp, message->profileId, 0, 0, DwcFriends_HandleAuthorisedProfile, 0);
    return 1;
}
