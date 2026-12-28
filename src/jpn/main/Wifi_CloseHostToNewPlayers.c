/* Wifi_CloseHostToNewPlayers: thunk — `DwcMatch_CloseHostToNewPlayers(Wifi_OnMatchClosedToNewPlayers, arg)` where Wifi_OnMatchClosedToNewPlayers is a function ptr arg.
 */

#include "../game/dwc_match.h"

extern int DwcMatch_CloseHostToNewPlayers(DwcClosedCallback callback, void *arg);
struct WifiSession;
extern void Wifi_OnMatchClosedToNewPlayers(void *arg);

int Wifi_CloseHostToNewPlayers(struct WifiSession *arg) {
    return DwcMatch_CloseHostToNewPlayers(Wifi_OnMatchClosedToNewPlayers, arg);
}
