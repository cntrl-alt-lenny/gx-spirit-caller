#include <nitro/os_cache.h>

#include "../game/library_objects.h"

extern void Snd_UnlockMutex(void);
extern void Snd_LockMutex(void);

/* Gives slot `slot` of the bank a wave archive, and moves the slot from the old archive's list of
 * users to the new one's. */
void SND_AssignWaveArc(SndBank *bank, int slot, SndWaveArc *waveArc) {
    SndWaveArcLink *link;
    SndWaveArc *head;
    SndWaveArcLink *n;

    Snd_LockMutex();
    head = bank->waveArcLink[slot].waveArc;
    if (head != 0) {
        if (waveArc == head) {
            Snd_UnlockMutex();
            return;
        }
        link = &bank->waveArcLink[slot];
        n = head->firstLink;
        if (link == n) {
            head->firstLink = bank->waveArcLink[slot].next;
            DC_StoreRange(bank->waveArcLink[slot].waveArc, 0x3c);
        } else {
            if (n != 0) {
                do {
                    SndWaveArcLink *nx = n->next;

                    if (link == nx) {
                        break;
                    }
                    n = nx;
                } while (n != 0);
            }
            n->next = bank->waveArcLink[slot].next;
            DC_StoreRange(n, 8);
        }
    }
    {
        SndWaveArcLink *old = waveArc->firstLink;

        waveArc->firstLink = &bank->waveArcLink[slot];
        bank->waveArcLink[slot].next = old;
        bank->waveArcLink[slot].waveArc = waveArc;
    }
    Snd_UnlockMutex();
    DC_StoreRange(bank, 0x3c);
    DC_StoreRange(waveArc, 0x3c);
}
