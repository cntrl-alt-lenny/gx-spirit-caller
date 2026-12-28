#include <nitro/os_irq.h>

#include <nitro/snd.h>

extern SndCommand *gSndPendingCommandHead;  /* head */
extern SndCommand *gSndCommandListTail;  /* tail */

void SND_PushCommand(SndCommand *command) {
    int saved = OS_DisableIrq();
    if (gSndCommandListTail == 0) {
        gSndCommandListTail = command;
        gSndPendingCommandHead = command;
    } else {
        gSndCommandListTail->next = command;
        gSndCommandListTail = command;
    }
    command->next = 0;
    OS_RestoreIrq(saved);
}
