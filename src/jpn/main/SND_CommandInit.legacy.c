#include <nitro/snd.h>

#define SND_SET_SHARED_WORK 0x1d

#include "../game/sound_shared_work.h"

extern void InitPXI(void);
extern void SND_PushCommand(SndCommand *command);
extern int SND_AllocCommand(int a);
extern SndCommand gSndCommandPool[];
extern SndCommand *gSndFreeCommands;
extern int gSndFinishedCommandTag, gSndPendingCommandHead, gSndCommandListTail,
    gSNDi_ReplyReadIndex, gSndSentListWriteIndex, gSndWaitingCommandListCount,
    gSndCurrentCommandTag;
extern void *gSndFreeCommandTail;
extern unsigned char data_021a7940[];
extern unsigned char gSndCommandPool_Last[];
extern SoundSharedWork gSndSharedWorkBuffer;
extern SoundSharedWork *gSndSharedWork;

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
    /* The pool has a separate symbol at byte 0x1000. Link 255 ends the free list. */
    ((SndCommand *)(data_021a7940 + (255 * sizeof(SndCommand) - 0x1000)))->next = 0;
    gSndFreeCommandTail = gSndCommandPool_Last;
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
