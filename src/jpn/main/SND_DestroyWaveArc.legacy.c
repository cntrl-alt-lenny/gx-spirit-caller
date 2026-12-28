/* SND_DestroyWaveArc: walks the linked list at obj->f_18, clearing each
 * node's first two fields and handing it to DC_StoreRange(node, 8)
 * before advancing (next is saved before the node is cleared).
 */
#include <nitro/os_cache.h>

extern void Snd_LockMutex(void);
extern void Snd_UnlockMutex(void);

#include "../game/library_objects.h"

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
