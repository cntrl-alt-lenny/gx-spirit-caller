/* SOCLi_CommandPacketHandler: worker thread. Peek a task, run it, then take it off the queue
 * and deliver its result with interrupts off. A null task ends the thread. The
 * loop never exits at the bottom, so the epilogue after it (0x0206bda8) is
 * unreachable. */
#include "../game/thread_ops.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/sockets.h"

void SOCLi_CommandPacketHandler(CommandPipe *pipe) {
    CommandPacket *task;
    int irq;
    int result;

    do {
        OS_ReadMessage(&pipe->queue, (void **)&task, 1);
        if (task == 0) {
            return;
        }
        result = task->callback(task);
        irq = OS_DisableIrq();
        OS_DisableScheduler();
        OS_ReceiveMessage(&pipe->queue, 0, 0);
        if (task->socket != 0) {
            task->socket->result = result;
        }
        if (task->reply != 0) {
            OS_SendMessage(task->reply, (void *)result, 0);
        }
        SOCLi_FreeCommandPacket(task);
        OS_EnableScheduler();
        OS_RestoreIrq(irq);
    } while (1);
}
