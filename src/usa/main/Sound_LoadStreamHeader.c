#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include "../game/sound.h"

extern void *NNS_SndArcGetStrmInfo(int strm);

/* Like Sound_LoadArchiveFile for the header of a stream. player is not used. Returns 1, or 0 on
 * failure and in direct mode. */
int Sound_LoadStreamHeader(SoundStreamPlayer *player, int soundNo, int flags) {
    SoundArcBlock *block;
    int fileId;
    int priority;
    SoundDef *def;

    if (gSoundLoadState.isDirect != 0) {
        return 0;
    }
    def = &gSoundDefs[(unsigned short)soundNo];
    priority = 0;
    if (flags & SOUND_LOAD_PRIORITY) {
        priority = 2;
        if (flags & SOUND_LOAD_PRIORITY_LOW) {
            priority = 1;
        }
    }
    fileId = ((SoundStrmInfo *)NNS_SndArcGetStrmInfo(def->arcNo))->fileId;
    block = Sound_FindArchiveBlock(fileId);
    if (block != 0) {
        block->refs++;
    } else {
        block = Sound_AllocateArchiveBlock(
            data_0219b250, SOUND_BLOCK_HEADER_SIZE + SOUND_STREAM_HEADER_SIZE, -32);
        if (block == 0) {
            return 0;
        }
        block->id = fileId;
        block->slot = 0;
        block->refs = 1;
        block->fileOffset = 0;
        block->priority = priority;
        block->type = SOUND_BLOCK_TYPE_SMALL;
        block->size = SOUND_STREAM_HEADER_SIZE;
        block->state = SOUND_BLOCK_QUEUED;
        if (flags & SOUND_LOAD_NOW) {
            if (Sound_ReadArchiveFile(0, fileId, SOUND_BLOCK_DATA(block), SOUND_STREAM_HEADER_SIZE, 0,
                              0) != SOUND_STREAM_HEADER_SIZE) {
                return 0;
            }
            block->state = SOUND_BLOCK_READY;
            NNS_SndArcSetFileAddress(fileId, (int)SOUND_BLOCK_DATA(block));
        }
        NNS_FndAppendListObject(gSoundArchiveBlocks, block);
    }
    Sound_AddBlockReference(block);
    gSoundLoadState.requestFlags = 0x81;
    return 1;
}
