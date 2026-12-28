#include "../game/graphics_file.h"
#include <nitro/os_cache.h>

/* Sends the images and palettes of a file to texture memory. texture and palette are offsets there;
 * a negative one leaves that part out. */
int Texture_Load(GraphicsFile *file, int texture, int palette) {
    int count = file->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)file + file->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case BLOCK_PALETTE: {
            PaletteBlock *colours = (PaletteBlock *)block;
            int size = colours->count * 2;

            if (size != 0 && palette >= 0) {
                DC_FlushRange(colours->colours, size);
                GX_BeginLoadTexPltt();
                GX_LoadTexPltt(colours->colours, palette, size);
                GX_EndLoadTexPltt();
            }
            break;
        }
        case BLOCK_IMAGE: {
            ImageBlock *image = (ImageBlock *)block;
            u32 size = image->size;
            char *data = image->data;

            if (size != 0 && texture >= 0) {
                if (image->format == IMAGE_FORMAT_4X4) {
                    int width = 1 << (image->width + 3);
                    int height = 1 << (image->height + 3);
                    u32 imageSize = size;       /* of both tables */

                    size = width * height / 4;
                    DC_FlushRange(data, imageSize);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    /* The second table goes to 0x20000 for the first 0x20000 bytes of textures, and
                     * to 0x30000 for those from 0x40000. */
                    GX_LoadTex(data + ((size + 3) & ~3), (u32)texture < 0x20000 ?
                        ((u32)texture / 2 + 0x20000) : (((u32)texture - 0x40000) / 2 + 0x30000),
                        (int)size / 2);
                    GX_EndLoadTex();
                } else {
                    DC_FlushRange(data, size);
                    GX_BeginLoadTex();
                    GX_LoadTex(data, texture, size);
                    GX_EndLoadTex();
                }
            }
            break;
        }
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    return 0;
}
