#include "../game/ov017_core.h"

/* Loads the pictures of the spirit. The colours go to video memory at the next vertical
 * blank. */
void Ov017_LoadSpirit(ClosetPlayer *player, SpriteFiles *paths) {
    void *colours;

    if (player->spirit == 0) {
        return;
    }
    OS_SPrintf(paths->ncer, gOv017_PathBustupNcer, player->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->nanr, gOv017_PathBustupNanr, player->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->ncgr, gOv017_PathBustupNcgr, player->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->nclr, gOv017_PathBustupNclr, player->spirit + SPIRIT_PORTRAITS);
    if (player->parts[PART_SPIRIT].files[0] != 0) {
        SpriteSet_Free(player->parts[PART_SPIRIT].animationBank, player->parts[PART_SPIRIT].sprites,
            player->parts[PART_SPIRIT].files);
        player->parts[PART_SPIRIT].files[1] = 0;
        player->parts[PART_SPIRIT].files[0] = 0;
    }
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&player->parts[PART_SPIRIT].animationBank, &player->parts[PART_SPIRIT].cellBank,
        player->parts[PART_SPIRIT].sprites, SPIRIT_PICTURE_OFFSET,
        PART_SPIRIT * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, paths, 1, -1,
        player->parts[PART_SPIRIT].files);
    gOv017_PlayerPalettes[2] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
