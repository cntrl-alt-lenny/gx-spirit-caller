#include "../game/ov017_core.h"

/* Loads the pictures of the player's clothes. The colours go to video memory at the next vertical
 * blank. */
void Ov017_LoadClothes(ClosetPlayer *player, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv017_PathWearNcer, player->clothes);
    OS_SPrintf(paths->nanr, gOv017_PathWearNanr, player->clothes);
    OS_SPrintf(paths->ncgr, gOv017_PathWearNcgr, player->clothes);
    OS_SPrintf(paths->nclr, gOv017_PathWearNclr, player->clothes);
    if (player->parts[PART_CLOTHES].files[0] != 0) {
        SpriteSet_Free(player->parts[PART_CLOTHES].animationBank,
            player->parts[PART_CLOTHES].sprites, player->parts[PART_CLOTHES].files);
        player->parts[PART_CLOTHES].files[1] = 0;
        player->parts[PART_CLOTHES].files[0] = 0;
    }
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&player->parts[PART_CLOTHES].animationBank, &player->parts[PART_CLOTHES].cellBank,
        player->parts[PART_CLOTHES].sprites, CLOTHES_PICTURE_OFFSET,
        PART_CLOTHES * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, paths, 1, -1,
        player->parts[PART_CLOTHES].files);
    gOv017_PlayerPalettes[0] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
