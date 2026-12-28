#include "../game/sound.h"

extern SoundReadSlot gSoundReadSlots[];

/* A free one of the two slots for the priority of the block. */
SoundReadSlot *Sound_FindFreeLoadSlot(SoundArcBlock *block) {
    int n = 0;
    SoundReadSlot *slot;

    n += block->priority << 1;
    slot = gSoundReadSlots + n;
    n = 2;
    do {
        if (slot->owner == 0) {
            return slot;
        }
        n--;
        slot++;
    } while (n > 0);
    return 0;
}
