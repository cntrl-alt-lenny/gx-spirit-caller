#include "../game/download_images.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "../game/download_play.h"

extern u32 _u32_div_f(u32 numerator, u32 denominator);
int Mb_BuildBlockTable(MbBlockTable *table, MbLayout *layout) {
    u16 *firstBlocks = table->firstBlocks;
    u32 total = 0;
    u8 i;

    if (layout == 0) {
        return 0;
    }
    for (i = 0; i < MB_SEGMENT_COUNT; i++) {
        table->offsets[i] = total;
        total += layout->segments[i].size;
    }
    firstBlocks[0] = 0;
    for (i = 0; i < MB_SEGMENT_COUNT; i++) {
        MbSegment *segment = &layout->segments[i];
        u32 unit = gMbWork->blockSize;
        u32 size = segment->size;
        u16 next = firstBlocks[i] + (u16)_u32_div_f(size + unit - 1, unit);
        if (Mb_CheckSegmentAddress(i, segment->address, size) == 0) {
            return 0;
        }
        if (i < MB_SEGMENT_COUNT - 1) {
            firstBlocks[i + 1] = next;
        } else {
            table->firstBlocks[MB_SEGMENT_COUNT] = next;
        }
    }
    return 1;
}
