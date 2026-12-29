/* DwcFriends_ResetCounterAndTick: start to count the calls of DwcFriends_PollPresence, after the login. */
#include "../game/dwc_friends.h"
#include "../game/dwc_session.h"
#include <nitro/os_time.h>

void DwcFriends_ResetCounterAndTick(void) {
    if (gDwcFriends == 0) {
        return;
    }
    gDwcFriends->pollCount = 0;
    gDwcFriends->pollTick = OS_GetTick();
}
