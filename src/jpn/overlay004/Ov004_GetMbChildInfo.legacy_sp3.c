#include "ov004_wifi.h"

DownloadPeer *Ov004_GetMbChildInfo(int index) {
    DownloadHost *work = gOv004_MbWork;

    if (work->status.connected & (1 << index)) {
        return &work->child[index - 1];
    }
    return 0;
}
