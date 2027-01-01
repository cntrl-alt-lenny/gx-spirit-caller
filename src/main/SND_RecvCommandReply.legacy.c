#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#include "game/sound_commands.h"

/* Takes the oldest list of commands back to the free ones once the sound processor has done it, and
 * returns it. If none is done it waits with SND_COMMAND_WAIT, and else returns NULL. */
SndCommand *SND_RecvCommandReply(int flags) {
    int saved;
    unsigned int finishedTag;
    SndCommand *list;
    SndCommand *tail;
    int index;

    saved = OS_DisableIrq();
    if (flags & SND_COMMAND_WAIT) {
        finishedTag = SNDi_GetFinishedCommandTag();
        if (gSndFinishedCommandTag == finishedTag) {
            do {
                OS_RestoreIrq(saved);
                OS_SpinWait(100);
                saved = OS_DisableIrq();
                finishedTag = SNDi_GetFinishedCommandTag();
            } while (gSndFinishedCommandTag == finishedTag);
        }
    } else {
        finishedTag = SNDi_GetFinishedCommandTag();
        if (gSndFinishedCommandTag == finishedTag) {
            OS_RestoreIrq(saved);
            return 0;
        }
    }
    index = gSNDi_ReplyReadIndex;
    list = gSndFlushedCommands[index];
    gSNDi_ReplyReadIndex = index + 1;
    if (index + 1 > SND_FLUSHED_LISTS - 1) {
        gSNDi_ReplyReadIndex = 0;
    }
    tail = list;
    while (tail->next != 0) {
        tail = tail->next;
    }
    if (gSndFreeCommandTail != 0) {
        gSndFreeCommandTail->next = list;
    } else {
        gSndFreeCommands = list;
    }
    gSndFreeCommandTail = tail;
    gSndWaitingCommandListCount -= 1;
    gSndFinishedCommandTag += 1;
    OS_RestoreIrq(saved);
    return list;
}
