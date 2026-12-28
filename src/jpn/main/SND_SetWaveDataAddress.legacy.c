#include <nitro/os_cache.h>

#include "../game/library_objects.h"

extern void Snd_LockMutex(void);
extern void Snd_UnlockMutex(void);

/* Stores the address of wave number index and writes it back to memory for the other processor. */
void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address) {
    Snd_LockMutex();
    waveArc->waveOffset[index] = address;
    DC_StoreRange(&waveArc->waveOffset[index], 4);
    Snd_UnlockMutex();
}
