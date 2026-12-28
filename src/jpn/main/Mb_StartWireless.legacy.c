/* Mb_StartWireless: starts the wireless library, or takes over the one that the caller has started.
 * 0, or 8 if it could not be started. */
#include "../game/download_play.h"

int Mb_StartWireless(void) {
    int result;

    gMbCommWork->packetsStarted = 0;
    gMbCommWork->connectedAids = 0;
    gMbCommWork->isEnding = 0;
    gMbCommWork->unk530[12] = 0;
    MBi_SetScanParamAt6(10);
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
