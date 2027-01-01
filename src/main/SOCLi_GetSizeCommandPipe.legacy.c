#include "game/sockets.h"

/* Room for a command pipe's message queue and its thread's stack, in bytes. */
int SOCLi_GetSizeCommandPipe(CommandPipeSettings *settings) {
    int x = SOCLi_RoundUp4(settings->queueLength << 2);
    int y = SOCLi_RoundUp4(settings->stackSize);

    return x + y;
}
