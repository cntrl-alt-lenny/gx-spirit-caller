#include <nitro/os_cache.h>

extern void Snd_UnlockMutex(void);
extern void Snd_LockMutex(void);

#include "../game/library_objects.h"

void SND_DestroyBank(SndBank *o) {
    int i;
    SndWaveArcLink *slot;
    SndWaveArc *head;
    SndWaveArcLink *n;

    Snd_LockMutex();
    slot = &o->waveArcLink[0];
    for (i = 0; i < 4; i++, slot++) {
        head = o->waveArcLink[i].waveArc;
        if (head != 0) {
            n = head->firstLink;
            if (slot == n) {
                head->firstLink = o->waveArcLink[i].next;
                DC_StoreRange(head, 0x3c);
            } else {
                if (n != 0) {
                    do {
                        SndWaveArcLink *nx = n->next;

                        if (slot == nx) {
                            break;
                        }
                        n = nx;
                    } while (n != 0);
                }
                n->next = o->waveArcLink[i].next;
                DC_StoreRange(n, 8);
            }
        }
    }
    Snd_UnlockMutex();
}
