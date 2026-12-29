#include "../game/cps_receive.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;

void *receive_packet(int *out) {
    int state = OS_DisableIrq();
    unsigned short size;
    unsigned char *buffer;
    while (gCpsReceiveReadOffset == gCpsReceiveWriteOffset) {
        gCpsReceiveWaitThread = gOsThreadInfo.current;
        OS_SleepThread(0);
        gCpsReceiveWaitThread = 0;
    }
    OS_RestoreIrq(state);
    buffer = gCPS_ReceiveBuffer;
    do {
        if (gCpsReceiveBufferSize - gCpsReceiveReadOffset < 2) {
            gCpsReceiveReadOffset = 0;
        }
        size = *(unsigned short *)(buffer + gCpsReceiveReadOffset);
        if (size == 0) {
            gCpsReceiveReadOffset = 0;
        }
    } while (size == 0);
    *out = size - 2;
    return gCPS_ReceiveBuffer + gCpsReceiveReadOffset + 2;
}
