#include "../game/wifi_link.h"

struct LinkTask;
extern void *gWifiExchangeStarted;

/* The error callback of the game's session; ignores what it is told. */
void Wifi_ClearLinkReady(int error, int errorCode, int errorType) {
    Wifi_GetLinkTask();
    gWifiExchangeStarted = 0;
}
