#include "../game/pxi_callbacks.h"
#include "../game/sound_commands.h"

#define SND_SET_SHARED_WORK 0x1d

#include "../game/sound_shared_work.h"

void SND_CommandInit(void) {
    int i;
    SndCommand *command;

    InitPXI();
    gSndFreeCommands = gSndCommandPool;
    command = gSndCommandPool;
    for (i = 0; i < 255; i++) {
        command->next = &gSndCommandPool[i + 1];
        command++;
    }
    gSndCommandPool[255].next = 0;
    gSndFreeCommandTail = &gSndCommandPool[255];
    gSndPendingCommandHead = 0;
    gSndCommandListTail = 0;
    gSndWaitingCommandListCount = 0;
    gSNDi_ReplyReadIndex = 0;
    gSndSentListWriteIndex = 0;
    gSndCurrentCommandTag = 1;
    gSndFinishedCommandTag = 0;
    gSndSharedWork = &gSndSharedWorkBuffer;
    SNDi_InitSharedWork(&gSndSharedWorkBuffer);
    command = (SndCommand *)SND_AllocCommand(1);
    if (command == 0) {
        return;
    }
    command->command = SND_SET_SHARED_WORK;
    command->sharedWork = gSndSharedWork;
    SND_PushCommand(command);
    SND_FlushCommand(1);
}
