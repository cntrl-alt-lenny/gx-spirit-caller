#include <nnsys/fnd.h>
#include "../game/sound.h"
#include "../game/library_objects.h"

extern int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);

/* The block of one wave of an archive, with one more reference; a new one is queued, or read at
 * once with SOUND_LOAD_NOW. Returns 0 when it cannot be had. waveArc is as
 * Sound_LoadInstrumentWaves leaves it: waveCount addresses, then the file's waveCount offsets. */
SoundArcBlock *Sound_AcquireWave(void *waveArc, int waveArcNo, unsigned int waveNo, int flags) {
    SndWaveArc *arc = waveArc;
    SoundArcBlock *block;
    unsigned int id;
    int address;
    int size;
    int priority;
    int direction;
    int offset;
    SndWaveArc *row;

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
    /* kind 13: Sound_ReadArchiveFile turns the wave archive's number into its file's */
    id = waveArcNo | (waveNo << 6) | (SOUND_ID_BUILT | 13 << 20);
    address = SND_GetWaveDataAddress(arc, waveNo);
    if (address) {
        block = (SoundArcBlock *)(address - SOUND_BLOCK_HEADER_SIZE);
        block->refs++;
    } else {
        block = Sound_FindArchiveBlock(id);
        if (block) {
            block->refs++;
        } else {
            /* row is the archive moved on by waveCount + waveNo words, so row->waveOffset[0]
             * and [1] are the file's offsets of this wave and the next, behind the addresses */
            row = (SndWaveArc *)((unsigned int *)arc + (arc->waveCount + waveNo));
            offset = row->waveOffset[0];
            size = ((waveNo < arc->waveCount - 1) ? row->waveOffset[1] : arc->fileSize) - offset;
            block = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size + SOUND_BLOCK_HEADER_SIZE,
                                               direction << 5);
            if (!block) {
                return 0;
            }
            block->id = id;
            block->slot = 0;
            block->refs = 1;
            block->fileOffset = offset;
            block->priority = priority;
            block->type = SOUND_BLOCK_TYPE_WAVE;
            block->size = size;
            block->state = SOUND_BLOCK_QUEUED;
            if (flags & SOUND_LOAD_NOW) {
                if (size != Sound_ReadArchiveFile(0, id, (char *)(block + 1), size, 0, offset)) {
                    return 0;
                }
                block->state = SOUND_BLOCK_READY;
            }
            NNS_FndAppendListObject(&gSoundArchiveBlocks, block);
        }
    }
    gSoundLoadState.requestFlags = 0x81;
    return block;
}
