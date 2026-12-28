#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include "../game/sound.h"

/* The block of a number: for a file whose address the library has, the block before it; else the
 * list is searched. */
SoundArcBlock *Sound_FindArchiveBlock(int id) {
    SoundArcBlock *block;
    void *list;

    if (!(id & SOUND_ID_BUILT)) {
        void *data = (void *)NNS_SndArcGetFileAddress(id);
        if (data) {
            return (SoundArcBlock *)((char *)data - SOUND_BLOCK_HEADER_SIZE);
        }
    }

    list = gSoundArchiveBlocks;
    block = 0;
    while ((block = NNS_FndGetNextListObject(list, block)) != 0 && block->id != id) {
    }
    return block;
}
