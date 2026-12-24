#include "../game/ov016_core.h"

/* Frees the sprites of the friend, and their colours if they are still waiting. */
int Ov016_FreeFriendInfo(FriendInfo *info) {
    FigureSprites *part = info->parts;
    int i;

    VBlank_ClearCallback();
    for (i = 0; i < PARTS; i++, part++) {
        if (part->files[0] != 0) {
            SpriteSet_Free(part->animationBank, part->sprites, part->files);
            part->files[1] = 0;
            part->files[0] = 0;
        }
        if (gOv016_FriendPalettes[i] != 0) {
            Task_InvokeLocked(gOv016_FriendPalettes[i]);
        }
    }
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(1) | BG_MAP(3);
    return 1;
}
