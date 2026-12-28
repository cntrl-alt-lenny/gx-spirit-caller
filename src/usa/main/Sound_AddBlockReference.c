#include "../game/sound.h"

/* Adds a block and its file number to the request that the cursors point into. */
void Sound_AddBlockReference(SoundArcBlock *block) {
    if (gSoundLoadState.idCursor == 0) {
        return;
    }
    *gSoundLoadState.idCursor = block->id;
    gSoundLoadState.idCursor[1] = 0xffff;
    gSoundLoadState.idCursor += 1;

    *gSoundLoadState.blockCursor = block;
    gSoundLoadState.blockCursor[1] = 0;
    gSoundLoadState.blockCursor += 1;

    gSoundCurrentBlockSlot[0]++;
}
