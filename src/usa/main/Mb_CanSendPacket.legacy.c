/* Mb_CanSendPacket: packetsStarted is set, no packet is on its way, the connection is not being
 * ended, and somebody is connected. */
#include "../game/download_play.h"

int Mb_CanSendPacket(void) {
    int result = 0;
    int isOpen = 0;
    int isFree = 0;
    MbLink *link = gMbCommWork;

    if (link->packetsStarted == 1 && link->isSending == 0) {
        isFree = 1;
    }
    if (isFree && link->isEnding == 0) {
        isOpen = 1;
    }
    if (isOpen && link->connectedAids != 0) {
        result = 1;
    }
    return result;
}
