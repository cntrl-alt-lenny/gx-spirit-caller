#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

extern void RequestCommandProc(void);

#include "game/sound_commands.h"
#include "game/pxi_callbacks.h"

#define MAX_WAITING_LISTS 8

/* Hands the collected commands to the sound processor. Returns 1 when that is done or there are
 * none; 0 if 8 lists are on their way already, or the channel is full, and it must not wait. */
int SND_FlushCommand(int flags) {
    int saved = OS_DisableIrq();

    if (gSndPendingCommandHead == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (gSndWaitingCommandListCount >= MAX_WAITING_LISTS) {
        if (!(flags & SND_COMMAND_WAIT)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        do {
            SND_RecvCommandReply(SND_COMMAND_WAIT);
        } while (gSndWaitingCommandListCount >= MAX_WAITING_LISTS);
    }
    DC_FlushRange(gSndCommandPool, sizeof(gSndCommandPool));
    if (PXI_SendWordByFifo(PXI_TAG_SOUND, (int)gSndPendingCommandHead, 0) < 0) {
        if (!(flags & SND_COMMAND_WAIT)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        if (PXI_SendWordByFifo(PXI_TAG_SOUND, (int)gSndPendingCommandHead, 0) < 0) {
            do {
                OS_RestoreIrq(saved);
                OS_SpinWait(100);
                saved = OS_DisableIrq();
            } while (PXI_SendWordByFifo(PXI_TAG_SOUND, (int)gSndPendingCommandHead, 0) < 0);
        }
    }
    if (flags & SND_COMMAND_REQUEST) {
        RequestCommandProc();
    }
    gSndFlushedCommands[gSndSentListWriteIndex] = gSndPendingCommandHead;
    gSndSentListWriteIndex++;
    if (gSndSentListWriteIndex > SND_FLUSHED_LISTS - 1) {
        gSndSentListWriteIndex = 0;
    }
    gSndPendingCommandHead = 0;
    gSndCommandListTail = 0;
    gSndWaitingCommandListCount++;
    gSndCurrentCommandTag++;
    OS_RestoreIrq(saved);
    return 1;
}
