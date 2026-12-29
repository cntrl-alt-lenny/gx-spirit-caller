/* Keep interrupts disabled while counting the pending commands. */

#include <nitro/os_irq.h>
#include "../game/sound_commands.h"

int Snd_CountUnsentCommands(void) {
    int saved = OS_DisableIrq();
    int count = 0;
    SndCommand *p = gSndPendingCommandHead;
    while (p != 0) {
        p = p->next;
        count++;
    }
    OS_RestoreIrq(saved);
    return count;
}
