#include "ov004_wifi.h"

u16 Ov004_FindMbChild(const u8 *macAddress) {
    DownloadHost *work = gOv004_MbWork;
    u16 bmp = work->status.connected;
    u16 i;

    for (i = 1; i < 2; i++) {
        if (bmp & (1 << i)) {
            const u8 *mac = work->child[i - 1].address;

            if (macAddress[0] == mac[0] && macAddress[1] == mac[1] && macAddress[2] == mac[2] &&
                macAddress[3] == mac[3] && macAddress[4] == mac[4] && macAddress[5] == mac[5]) {
                return work->child[i - 1].consoleNumber;
            }
        }
    }
    return 0;
}
