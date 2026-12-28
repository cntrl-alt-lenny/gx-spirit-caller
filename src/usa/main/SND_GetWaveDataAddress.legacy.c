#include "../game/library_objects.h"

extern void Snd_LockMutex(void);
extern void Snd_UnlockMutex(void);

/* The table holds an address, an offset from the start of the archive, or 0. */
int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index) {
    int address;
    Snd_LockMutex();
    address = waveArc->waveOffset[index];
    if (address == 0) {
        goto none;
    }
    if ((unsigned int)address < 0x2000000) {
        address = (int)((char *)waveArc + address);
    }
    goto done;
none:
    address = 0;
done:
    Snd_UnlockMutex();
    return address;
}
