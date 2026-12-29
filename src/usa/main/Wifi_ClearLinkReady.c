#include "../game/wifi_data.h"
#include "../game/wifi_link.h"

struct LinkTask;

/* The error callback of the game's session; ignores what it is told. */
void Wifi_ClearLinkReady(int error, int errorCode, int errorType) {
    Wifi_GetLinkTask();
    gWifiExchangeStarted = 0;
}
