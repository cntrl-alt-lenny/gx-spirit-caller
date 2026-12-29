#include "../game/sound_commands.h"
#include <nitro/os_cache.h>

#include "../game/library_objects.h"

/* Stores the address of wave number index and writes it back to memory for the other processor. */
void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address) {
    Snd_LockMutex();
    waveArc->waveOffset[index] = address;
    DC_StoreRange(&waveArc->waveOffset[index], 4);
    Snd_UnlockMutex();
}
