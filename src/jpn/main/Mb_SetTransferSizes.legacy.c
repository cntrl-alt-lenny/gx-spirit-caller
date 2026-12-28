/* Mb_SetTransferSizes: before the start, sets the size of the parent's packets and how many
 * children there may be. 0 if it is too late or Mb_CheckTransferBudget does not allow the sizes. */
#include "../game/download_play.h"
#include <nitro/os_irq.h>

#define CHILD_PACKET_SIZE 8

int Mb_SetTransferSizes(int parentPacketSize, int maxChildren) {
    int irq = OS_DisableIrq();

    if (gMbCommWork->isStarted != 0) {
        OS_RestoreIrq(irq);
        return 0;
    }
    if (Mb_CheckTransferBudget(parentPacketSize, CHILD_PACKET_SIZE, maxChildren) == 0) {
        OS_RestoreIrq(irq);
        return 0;
    }
    gMbCommWork->parameter.maxChildren = (unsigned short)maxChildren;
    gMbCommWork->parentPacketSize = (unsigned short)parentPacketSize;
    gMbCommWork->childPacketSize = CHILD_PACKET_SIZE;
    OS_RestoreIrq(irq);
    return 1;
}
