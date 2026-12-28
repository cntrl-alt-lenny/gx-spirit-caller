/* MBi_SendMP: sends a packet, as parent or as child. 0 if it was accepted, 1 if packets cannot be
 * sent now, else the error of the wireless library. */
#include "../game/download_play.h"

int MBi_SendMP(void *data, int size, int aids) {
    MbLink *link = gMbCommWork;
    unsigned short dataSize = (unsigned short)size;
    unsigned short receivers = (unsigned short)aids;
    int result;

    if (link->packetsStarted == 0 || link->isEnding == 1) {
        return 1;
    }
    switch (link->role) {
    case MB_ROLE_PARENT: {
        unsigned short unused = (link->unk52c == 0) ? 1000 : 0;

        result = Mb_SendPortData(link->wirelessCallback, data, dataSize, unused, receivers);
        if (result == WM_ERRCODE_OPERATING) {
            gMbCommWork->isSending = 1;
        }
        if (result == WM_ERRCODE_OPERATING) {
            result = WM_ERRCODE_SUCCESS;
        }
        return result;
    }
    case MB_ROLE_CHILD:
        result = Mb_SendPortData(Mb_HandleChildWirelessEvent, data, dataSize, 0, receivers);
        if (result == WM_ERRCODE_OPERATING) {
            gMbCommWork->isSending = 1;
        }
        if (result == WM_ERRCODE_OPERATING) {
            result = WM_ERRCODE_SUCCESS;
        }
        return result;
    default:
        return 1;
    }
}
