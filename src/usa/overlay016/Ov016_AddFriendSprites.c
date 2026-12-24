#include "../game/ov016_core.h"

typedef struct {
    int y[8];
} FloatOffsets;

/* Adds the sprites of the friend and, floating up and down, of the spirit. Somebody
 * not met since the code was typed has only one picture, in the place of the face. */
int Ov016_AddFriendSprites(FriendInfo *info) {
    int position[2];
    int x = info->x;
    int y = info->y;
    Friend *friend = &gOv016_Friends[info->friend];

    position[0] = FX(x);
    position[1] = FX(y);
    if (info->changed == 0 && friend->isUsed != 0) {
        if (friend->looks != 0) {
            /* The hair has two cells, one in front of everything and one behind. */
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_HAIR].sprites[0]->cell, position, 0, 0, 0,
                0, 3, 0, 0, 0, 0);
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_HAIR].sprites[0]->cell + CELL_SIZE,
                position, 0, 0, 0, 4, 3, 0, 0, 0, 0);
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_FACE].sprites[0]->cell, position, 0, 0, 0,
                1, 3, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE, 0, 0);
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_CLOTHES].sprites[0]->cell, position, 0, 0,
                0, 3, 3, CLOTHES_PICTURE_OFFSET, PART_CLOTHES * EXTENDED_PALETTE_SIZE, 0, 0);
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_DISK].sprites[0]->cell, position, 0, 0, 0,
                2, 3, DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE, 0, 0);
            {
                int phase = (gSharedState.frame >> 3) & 7;
                int y = info->spiritY;
                FloatOffsets offsets = *(const FloatOffsets *)gOv016_FloatOffsets;

                y += offsets.y[phase];
                position[0] = FX(info->spiritX);
                position[1] = FX(y);
                if (info->spirit != 0) {
                    SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_SPIRIT].sprites[0]->cell, position,
                        0, 0, 0, 5, 3, SPIRIT_PICTURE_OFFSET, PART_SPIRIT * EXTENDED_PALETTE_SIZE,
                        0, 0);
                }
            }
        } else {
            SpriteList_AddCell(ENGINE_MAIN, info->parts[PART_FACE].sprites[0]->cell, position, 0, 0, 0,
                1, 3, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE, 0, 0);
        }
    }
    return 1;
}
