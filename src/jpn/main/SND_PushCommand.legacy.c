#include <nitro/os_irq.h>

#include "../game/sound_commands.h"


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
