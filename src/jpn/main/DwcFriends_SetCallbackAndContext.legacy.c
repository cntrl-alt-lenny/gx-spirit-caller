/* The same code as in Europe; only the header gives the second value as a number, not as the
 * session it stands for. */
#include "../game/dwc_session.h"

int DwcFriends_SetCallbackAndContext(void (*callback)(int friendIndex, int arg), int arg) {
    if (gDwcFriends == 0) {
        return 0;
    }
    gDwcFriends->buddyCallback = callback;
    gDwcFriends->buddyArg = arg;
    return 1;
}
