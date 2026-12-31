#include "../game/socket_service.h"
#include "../game/thread_ops.h"
#include "../game/sockets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* Waits for the pipe's thread to end, then drops the commands that are left. Who waits for the
 * result of one gets -11. The pipe's memory belongs to the socket. */
void SOCLi_FreeCommandPipe(CommandPipe *pipe) {
    int irq;
    CommandPacket *packet;

    if (pipe == 0) {
        return;
    }
    OS_JoinThread(&pipe->thread);
    irq = OS_DisableIrq();
    OS_DisableScheduler();
    if (OS_ReceiveMessage(&pipe->queue, &packet, 0) != 0) {
        do {
            if (packet != 0) {
                OSMessageQueue *reply = packet->reply;
                if (reply != 0) {
                    OS_SendMessage(reply, (void *)-11, 0);
                }
                SOCLi_FreeCommandPacket(packet);
            }
        } while (OS_ReceiveMessage(&pipe->queue, &packet, 0) != 0);
    }
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_RestoreIrq(irq);
}
