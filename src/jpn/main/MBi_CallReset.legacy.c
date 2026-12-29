#include "../game/download_play.h"

extern void Mb_ReportWirelessError(unsigned short, int);

int MBi_CallReset(void) {
    int result = WM_Reset(gMbCommWork->wirelessCallback);

    Mb_ReportWirelessError(1, result);
    if (result == WM_ERRCODE_OPERATING) {
        result = WM_ERRCODE_SUCCESS;
    }
    return result;
}
