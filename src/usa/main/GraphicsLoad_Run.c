#include "../game/graphics_file.h"

extern void DC_StoreAll(void);

int GraphicsLoad_Run(GraphicsLoadRequest *load) {
    GraphicsFile *header = load->file;
    int count = header->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case BLOCK_PALETTE:
            if (load->paletteOffset != -1) {
                GraphicsLoad_LoadPalette(load, (PaletteBlock *)block);
            }
            break;
        case BLOCK_BACKGROUND:
            GraphicsLoad_LoadBackground(load, (BackgroundBlock *)block);
            break;
        case BLOCK_SPRITES:
            GraphicsLoad_LoadSprites(load, (SpriteBlock *)block);
            break;
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    DC_StoreAll();
    return 0;
}
