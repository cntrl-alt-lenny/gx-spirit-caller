#include "../game/ov014_core.h"

/* Adds the sprites of the character in the middle of the upper screen. For one frame after a
 * change there are none, because the new colours are not there yet. */
int Ov014_AddPlayerSprites(CharaMakePlayer *player) {
    int position[2];

    position[0] = FX(128);
    position[1] = FX(96);
    if (player->changed != 0) {
        player->changed = 0;
    } else {
        /* The hair has two cells, one in front of everything and one behind. */
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_HAIR].sprite->cell, position, 0, 0, 0, 0, 0,
            0, 0, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_HAIR].sprite->cell + CELL_SIZE, position, 0,
            0, 0, 0, 3, 0, 0, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_FACE].sprite->cell, position, 0, 0, 0, 0, 1,
            FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_CLOTHES].sprite->cell, position, 0, 0, 0, 0,
            2, CLOTHES_PICTURE_OFFSET, PART_CLOTHES * EXTENDED_PALETTE_SIZE, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_DISK].sprite->cell, position, 0, 0, 0, 0, 1,
            DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE, 0, 0);
    }
    return 1;
}
