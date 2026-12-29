/* DwcFriends_PollPresence: see what the presence server has sent, but only every 300 milliseconds.
 * Return its result, or 0 if it is too early. */
#include "../game/buddy_profiles.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"
#include <nitro/os_time.h>

enum { POLL_MILLISECONDS = 300 };

int DwcFriends_PollPresence(void) {
    int result = 0;
    DwcFriendsWork *work = gDwcFriends;

    if (DWC_TICKS_TO_MS(OS_GetTick() - work->pollTick) >= POLL_MILLISECONDS) {
        work->pollCount++;
        result = Gp_UpdateConnection(gDwcFriends->gp);
        gDwcFriends->pollTick = OS_GetTick();
    }
    return result;
}
