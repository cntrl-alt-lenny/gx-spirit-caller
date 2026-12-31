#include "../game/sockets.h"
#include <nitro/os_sync.h>

/* Sets up a pipe and starts its thread. `buffer` holds the queue's slots, then the thread's stack.
 * Returns the end of the stack. */
void *SOCLi_InitCommandPipe(void *buffer, CommandPipe *pipe, CommandPipeSettings *settings) {
    void *stackTop;

    stackTop = (char *)buffer + SOCLi_GetSizeCommandPipe(settings);

    OS_InitMessageQueue(&pipe->queue, buffer, settings->queueLength);

    OS_InitMutex(&pipe->mutex);

    OS_CreateThread(&pipe->thread, SOCLi_CommandPacketHandler, pipe, stackTop,
                    settings->stackSize, settings->priority);

    OS_WakeupThreadDirect(&pipe->thread);

    return stackTop;
}
