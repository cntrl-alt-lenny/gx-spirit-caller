#include "../game/network_packets.h"
#include "../game/cps_receive.h"
#include <nitro/os_irq.h>

/* The target rereads the queue cursor before indexing and after updating it. */
void throw_packet(void) {
    int state = OS_DisableIrq();

    gCpsReceiveReadOffset = gCpsReceiveReadOffset + *(unsigned short *)(gCPS_ReceiveBuffer + gCpsReceiveReadOffset);
    if (gCpsReceiveReadOffset >= gCpsReceiveBufferSize) {
        gCpsReceiveReadOffset = 0;
    }
    OS_RestoreIrq(state);
}
