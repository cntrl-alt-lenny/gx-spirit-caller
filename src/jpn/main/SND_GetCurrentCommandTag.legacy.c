#include "../game/sound_commands.h"
#include <nitro/os_irq.h>


int SND_GetCurrentCommandTag(void) {
    int saved = OS_DisableIrq();
    unsigned int v = gSndPendingCommandHead == 0 ? gSndFinishedCommandTag : gSndCurrentCommandTag;
    OS_RestoreIrq(saved);
    return v;
}
