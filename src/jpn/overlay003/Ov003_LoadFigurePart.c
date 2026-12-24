#include "../game/ov003_core.h"

void Ov003_LoadFigurePart(Janken *janken, int side, int part, SpriteFiles *files) {
    int picture;                    /* steps of 128 bytes */
    int engine;
    int palette;

    switch (part) {
    default:
    case PART_HAIR:
        picture = 0xc0;
        break;
    case PART_FACE:
        picture = 0x180;
        break;
    case PART_CLOTHES:
        picture = 0x200;
        break;
    case PART_DISK:
        picture = 0x300;
        break;
    case PART_SPIRIT:
        picture = 0x380;
        break;
    }
    palette = part + 1;
    if (side != SIDE_PLAYER) {
        engine = ENGINE_MAIN;
    } else {
        engine = ENGINE_SUB;
    }
    SpriteSet_Load(&janken->figures[side].animationBanks[part],
        &janken->figures[side].cellBanks[part], janken->figures[side].sprites[part],
        picture << 7, palette * EXTENDED_PALETTE_SIZE, engine, files, 1, EXTENDED_PALETTE_SIZE,
        janken->figures[side].files[part]);
}
