#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct Header {
    unsigned char pad[12];
    unsigned short offset, count;
} Header;

typedef struct Block {
    unsigned int tag, length;
    unsigned char format, width, height, pad;
    int extra, size;
} Block;

int Texture_Load(Header *file, int texture, int palette) {
    int count = file->count;
    Block *block = (Block *)((char *)file + file->offset);
    int i;

    for (i = 0; i < count; i++) {
        if (block->tag != 0x45474d49) {
            if (block->tag == 0x544c4150) {
                int size = *(int *)((char *)block + 8) * 2;

                if (size != 0 && palette >= 0) {
                    DC_FlushRange((char *)block + 12, size);
                    GX_BeginLoadTexPltt();
                    GX_LoadTexPltt((char *)block + 12, palette, size);
                    GX_EndLoadTexPltt();
                }
            }
        } else {
            unsigned int size = block->size;
            char *data = (char *)block + 20;

            if (size != 0 && texture >= 0) {
                if (block->format == 5) {
                    int width = 1 << (block->width + 3);
                    int height = 1 << (block->height + 3);
                    unsigned int originalSize = size;

                    size = width * height / 4;
                    DC_FlushRange(data, originalSize);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    GX_LoadTex(data + ((size + 3) & ~3), (unsigned int)texture < 0x20000 ?
                        ((unsigned int)texture / 2 + 0x20000) : (((unsigned int)texture - 0x40000) /
                        2 + 0x30000), (int)size / 2);
                    GX_EndLoadTex();
                } else {
                    DC_FlushRange(data, size);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    GX_EndLoadTex();
                }
            }
        }
        block = (Block *)((char *)block + block->length);
    }
    return 0;
}
