#include "../game/graphics_file.h"

static inline u16 swap16(u16 value) {
    return (u16)((u8)(value >> 8) | ((u8)value << 8));
}

static inline u32 swap32(u32 value) {
    return swap16((u16)((value >> 16) & 0xffff)) | (swap16(value) << 16);
}

void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag) {
    int count = file->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)file + file->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        if (block->tag == swap32(tag)) {
            return block;
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    return 0;
}
