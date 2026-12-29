/* Dwc_StartFriendUpdate: bring the saved friends and the server's list of them into line. Return 0
 * if this console is not logged in or does so already. */
#include "../game/dwc_session.h"

extern void DwcFriends_BeginUpdate(char *unused0, char *unused1, DwcUpdateCallback callback,
    int arg, DwcStatusCallback statusCallback, int statusArg, DwcRemovedCallback removedCallback,
    int removedArg);
extern void Dwc_HandleFriendUpdateDone(int error, int isChanged, int unused);
extern int Dwc_StartFriendUpdate(int unused, DwcUpdateCallback callback, int arg,
    DwcStatusCallback statusCallback, int statusArg, DwcRemovedCallback removedCallback,
    int removedArg);

int Dwc_StartFriendUpdate(int unused, DwcUpdateCallback callback, int arg,
                          DwcStatusCallback statusCallback, int statusArg,
                          DwcRemovedCallback removedCallback, int removedArg) {
    if (Dwc_HasError() != 0 || gDwcControl->state < DWC_SESSION_ONLINE
        || gDwcControl->state == DWC_SESSION_UPDATING_FRIENDS) {
        return 0;
    }
    gDwcControl->updateCallback = callback;
    gDwcControl->updateArg = arg;
    Dwc_SetSessionState(DWC_SESSION_UPDATING_FRIENDS);
    DwcFriends_BeginUpdate(gDwcControl->login.authToken, gDwcControl->login.challenge,
                           Dwc_HandleFriendUpdateDone, 0, statusCallback, statusArg, removedCallback,
                           removedArg);
    return 1;
}
