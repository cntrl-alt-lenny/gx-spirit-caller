#include <nitro/os_sync.h>

#include "../game/sockets.h"

/* Puts the packet into the pipe. A waiting caller gets the result of its `callback`, through a
 * queue of one message; others get what sending returns. */
int SOCLi_ExecCommandPacket(void *pipe, CommandPacket *packet) {
    int replyQueue[9];
    int result;
    int replySlot;

    if (packet->wait == 1) {
        OS_InitMessageQueue(replyQueue, &replySlot, 1);
        packet->reply = (OSMessageQueue *)replyQueue;
        SOCLi_SendCommandPacket(pipe, packet);
        OS_ReceiveMessage(replyQueue, &result, 1);
    } else {
        packet->reply = 0;
        result = SOCLi_SendCommandPacket(pipe, packet);
    }
    return result;
}
