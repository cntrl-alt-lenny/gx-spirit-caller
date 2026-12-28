#include "../game/ov014_core.h"

/* Loads the sprites of new hair. The colours wait for the vertical blank. */
void Ov014_LoadHair(CharaMakePlayer *player) {
    char paths[4][PATH_SIZE];
    char *files[4];                 /* a SpriteFiles, filled in a loop */
    void *colours;
    char *file;
    int i;

    OS_SPrintf(paths[0], gOv014_PathHairNcer, player->hair);
    OS_SPrintf(paths[1], gOv014_PathHairNanr, player->hair);
    OS_SPrintf(paths[2], gOv014_PathHairNcgr, player->hair);
    OS_SPrintf(paths[3], gOv014_PathHairNclr, player->hair);
    for (i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    if (player->parts[PART_HAIR].files[0] != 0) {
        SpriteSet_Free(player->parts[PART_HAIR].animationBank, &player->parts[PART_HAIR].sprite,
            player->parts[PART_HAIR].files);
        player->parts[PART_HAIR].files[1] = 0;
        player->parts[PART_HAIR].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_HAIR].animationBank, &player->parts[PART_HAIR].cellBank,
        &player->parts[PART_HAIR].sprite, 0, 0, ENGINE_MAIN, (SpriteFiles *)files, 1, -1,
        player->parts[PART_HAIR].files);
    file = SpriteFile_LoadPalette(&colours, files[3]);
    gOv014_PlayerPalettes[0] = file;
}
