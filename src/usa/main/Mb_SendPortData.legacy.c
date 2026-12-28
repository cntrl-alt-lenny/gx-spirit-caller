#include "../game/download_play.h"

/* Sends data to the download play port of the consoles in `aids`, and reports a failure. */
int Mb_SendPortData(WmCallback callback, void *data, unsigned int size, int unused,
                    unsigned short aids) {
    int result = WM_SetMPDataToPortEx(callback, 0, data, size, aids, MB_PORT, 3);

    Mb_ReportWirelessError(15, result);
    return result;
}
