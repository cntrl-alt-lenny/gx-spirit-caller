#include "../game/download_play.h"

/* Find the segment from the block boundaries and shorten its final block if needed. */
int Mb_GetBlockRange(MbBlock *block, MbBlockTable *table, unsigned int number, MbLayout *layout) {
    signed char i;
    unsigned int offset;
    MbSegment *segment;

    if (number >= table->firstBlocks[MB_SEGMENT_COUNT]) {
        return 0;
    }
    for (i = MB_SEGMENT_COUNT - 1; i >= 0; i--) {
        if (number >= table->firstBlocks[i]) {
            break;
        }
    }
    if (i < 0) {
        return 0;
    }
    offset = number - table->firstBlocks[i];
    unsigned int byteOffset = offset * gMbWork->blockSize;
    segment = &layout->segments[i];
    block->size = segment->size - byteOffset;
    if (block->size > gMbWork->blockSize) {
        block->size = gMbWork->blockSize;
    }
    block->offset = byteOffset + table->offsets[i];
    block->loadAddress = byteOffset + segment->loadAddress;
    block->segment = i;
    return 1;
}

