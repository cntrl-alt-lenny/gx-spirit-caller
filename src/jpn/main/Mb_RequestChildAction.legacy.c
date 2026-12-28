/* Mb_RequestChildAction: notes what is to happen with a child; Mb_HandleChildPacket does it when
 * the child's next packet of the right type arrives. 0 if the child is not in the state for it. */
#include "../game/download_play.h"
#include <nitro/os_irq.h>

int Mb_RequestChildAction(unsigned int child, unsigned int action) {
    int request;
    int neededState;
    int irq;

    irq = OS_DisableIrq();
    switch (action) {
    case MB_ACTION_REFUSE:
        neededState = MB_CHILD_ASKING;
        request = MB_REQUEST_REFUSE;
        break;
    case MB_ACTION_ACCEPT:
        neededState = MB_CHILD_ASKING;
        request = MB_REQUEST_ACCEPT;
        break;
    case MB_ACTION_DOWNLOAD:
        neededState = MB_CHILD_WAITING;
        request = MB_REQUEST_DOWNLOAD;
        break;
    case MB_ACTION_BOOT:
        neededState = MB_CHILD_DOWNLOADED;
        request = MB_REQUEST_BOOT;
        break;
    default:
        OS_RestoreIrq(irq);
        return 0;
    }
    if (gMbWork && Mb_IsValidChildId(child)) {
        int index = child - 1;

        if (neededState == gMbWork->childStates[index]) {
            gMbWork->childRequests[index] = request;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
