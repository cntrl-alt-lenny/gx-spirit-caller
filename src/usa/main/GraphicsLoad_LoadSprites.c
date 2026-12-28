#include "../game/graphics_file.h"

#include <nitro/os_cache.h>

extern unsigned short _u32_div_f(int a, int b);

int GraphicsLoad_LoadSprites(GraphicsLoadRequest *load, SpriteBlock *sprites) {
    int tileStart;
    char *data;

    data = sprites->data;
    tileStart = (sprites->tableSize + 3) & ~3;

    if (sprites->tableSize != 0) {
        load->spriteData = data;
        load->spriteCount = _u32_div_f(sprites->tableSize, sprites->entrySize);
        load->unk14 = sprites->unk09;
        load->format = sprites->format;
        load->unk18 = sprites->unk18;
    }
    if (load->tileOffset != -1 && sprites->tileSize != 0) {
        DC_FlushRange(data + tileStart, sprites->tileSize);
        switch (load->layer) {
        case LAYER_OBJ:
            GX_LoadOBJ(data + tileStart, load->tileOffset, sprites->tileSize);
            break;
        case LAYER_DB_OBJ:
            GXS_LoadOBJ(data + tileStart, load->tileOffset, sprites->tileSize);
            break;
        }
    }
    return 0;
}
