/* Dwc_HandleFriendUpdateDone: the update of the friends has ended. Go back to the state before it and tell the
 * game. */
#include "../game/dwc_session.h"

void Dwc_HandleFriendUpdateDone(int error, int isChanged, int unused) {
    if (gDwcControl->previousState != DWC_SESSION_UPDATING_FRIENDS) {
        Dwc_SetSessionState(gDwcControl->previousState);
    }
    gDwcControl->updateCallback(error, isChanged, gDwcControl->updateArg);
}
