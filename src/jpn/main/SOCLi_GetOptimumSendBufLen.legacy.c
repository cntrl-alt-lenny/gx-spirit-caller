#include "../game/socket_config.h"
#include <nitro/os_irq.h>

#include "../game/cps.h"

int SOCLi_GetOptimumSendBufLen(int size) {
    CpsSocket *socket = gOsThreadInfo.current->socket;
    int saved = OS_DisableIrq();
    int quantum;
    int count;

    if (socket != 0) {
        int segmentSize = socket->peerMss;

        if (segmentSize != 0 && socket->peerWindow != 0) {
            int window = socket->peerWindow;
            int localMss = gSOCLi_CpsSettings.mss;

            if (segmentSize > window) {
                segmentSize = window;
            }
            if (segmentSize > localMss) {
                segmentSize = localMss;
            }
            quantum = segmentSize * 2;
        } else {
            quantum = gSOCLi_CpsSettings.mss * 2;
        }
    } else {
        quantum = gSOCLi_CpsSettings.mss * 2;
    }
    OS_RestoreIrq(saved);
    if (quantum > 0) {
        count = size / quantum;
        if (count > 0) {
            return quantum * count;
        }
    }
    return size;
}
