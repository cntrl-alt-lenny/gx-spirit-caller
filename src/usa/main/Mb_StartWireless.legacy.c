#include "../game/download_play.h"

/* When the caller keeps the library, install the callback without calling WM_Initialize. */
int Mb_StartWireless(void) {
    int result;

    gMbCommWork->packetsStarted = 0;
    gMbCommWork->connectedAids = 0;
    gMbCommWork->isEnding = 0;
    gMbCommWork->ownerNameAndList[12] = 0;
    MBi_SetScanTime(10);
    if (gMbWork->isLibraryKept == 0) {
        do {
            result = WM_Initialize((void *)gMbWirelessBuffer, gMbCommWork->wirelessCallback,
                gMbDmaChannel);
        } while (result == WM_ERRCODE_WM_DISABLE);
        if (result != WM_ERRCODE_OPERATING) {
            return 8;
        }
        WM_SetIndCallback(gMbCommWork->wirelessCallback);
        gMbCommWork->isStarted = 1;
        return 0;
    }
    WM_SetIndCallback(gMbCommWork->wirelessCallback);
    gMbCommWork->isStarted = 1;
    MBi_OnInitializeDone();
    return 0;
}
