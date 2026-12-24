#include "ov004_wifi.h"

#define FILE_HEADER_SIZE 0x20

/* The first block of a "bmg" file; the texts are in the second one. */
typedef struct {
    u32 kind;
    u32 size;
    u8 unk08[8];
    u8 offsets[1];
} OffsetBlock;

MessageFile *Ov004_LoadMessages(const char *path) {
    u32 size;
    MessageFile *file;
    OffsetBlock *block;

    file = Ov004_TakeFromPool(gOv004_MessageFiles->pool);
    file->file = Ov004_LoadFile(path, &size, 4);
    block = (OffsetBlock *)(file->file + FILE_HEADER_SIZE);
    file->offsets = (int *)block->offsets;
    file->texts = (u8 *)block + block->size + 8;
    return file;
}
