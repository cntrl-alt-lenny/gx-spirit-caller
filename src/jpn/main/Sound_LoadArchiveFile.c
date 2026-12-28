#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include "../game/sound.h"

extern unsigned int NNS_SndArcGetFileSize(unsigned int file);

/* The block of a whole archive file, with one more reference, added to the request at the
 * cursors. A new one is queued, or read at once with SOUND_LOAD_NOW. In direct mode returns the
 * library's address of the file instead. Returns 0 on failure. */
void *Sound_LoadArchiveFile(int fileId, int type, int flags) {
    SoundArcBlock *block;
    int direction, priority;

    if (gSoundLoadState.isDirect != 0) {
        return (void *)NNS_SndArcGetFileAddress(fileId);
    }

    if (flags & SOUND_LOAD_PRIORITY) {
        direction = -1;
        priority = 2;
        if (flags & SOUND_LOAD_PRIORITY_LOW) {
            priority = 1;
        }
    } else {
        priority = 0;
        direction = 1;
    }

    block = Sound_FindArchiveBlock(fileId);
    if (block != 0) {
        block->refs = block->refs + 1;
    } else {
        unsigned int size = NNS_SndArcGetFileSize(fileId);
        if (size == 0) {
            return 0;
        }

        block = Sound_AllocateArchiveBlock(data_0219b250, size + SOUND_BLOCK_HEADER_SIZE,
                                           direction << 5);
        if (block == 0) {
            return 0;
        }

        block->id = fileId;
        block->slot = 0;
        block->refs = 1;
        block->fileOffset = 0;
        block->priority = priority;
        block->type = type;
        block->size = size;
        block->state = SOUND_BLOCK_QUEUED;

        if (flags & SOUND_LOAD_NOW) {
            if ((unsigned int)Sound_ReadArchiveFile(0, fileId, SOUND_BLOCK_DATA(block), size, 0, 0) !=
                size) {
                return 0;
            }
            block->state = SOUND_BLOCK_READY;
            NNS_SndArcSetFileAddress(fileId, (unsigned int)SOUND_BLOCK_DATA(block));
        }
        NNS_FndAppendListObject(gSoundArchiveBlocks, block);
    }

    gSoundLoadState.requestFlags = 0x81;
    Sound_AddBlockReference(block);
    return block;
}
