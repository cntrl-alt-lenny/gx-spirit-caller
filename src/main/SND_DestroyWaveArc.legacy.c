/* Cuts the links between a wave archive and the banks that use it. */
#include "game/sound_commands.h"
#include <nitro/os_cache.h>

#include "game/library_objects.h"

void SND_DestroyWaveArc(SndWaveArc *obj) {
    SndWaveArcLink *node;

    Snd_LockMutex();
    node = obj->firstLink;

    if (node != 0) {
        do {
            SndWaveArcLink *next = node->next;
            node->waveArc = 0;
            node->next = 0;
            DC_StoreRange(node, 8);
            node = next;
        } while (node != 0);
    }

    Snd_UnlockMutex();
}
