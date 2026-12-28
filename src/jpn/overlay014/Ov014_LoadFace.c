#include "../game/ov014_core.h"

/* Loads the sprites of a new face. The colours wait for the vertical blank. */
void Ov014_LoadFace(CharaMakePlayer *player) {
    char paths[4][PATH_SIZE];
    char *files[4];                 /* a SpriteFiles, filled in a loop */
    void *colours;
    char *file;
    int i;

    OS_SPrintf(paths[0], gOv014_PathFaceNcer, player->face);
    OS_SPrintf(paths[1], gOv014_PathFaceNanr, player->face);
    OS_SPrintf(paths[2], gOv014_PathFaceNcgr, player->face);
    OS_SPrintf(paths[3], (char *)gOv014_PathFaceNclr, player->face);
    for (i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    if (player->parts[PART_FACE].files[0] != 0) {
        SpriteSet_Free(player->parts[PART_FACE].animationBank, &player->parts[PART_FACE].sprite,
            player->parts[PART_FACE].files);
        player->parts[PART_FACE].files[1] = 0;
        player->parts[PART_FACE].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_FACE].animationBank, &player->parts[PART_FACE].cellBank,
        &player->parts[PART_FACE].sprite, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, (SpriteFiles *)files, 1, -1, player->parts[PART_FACE].files);
    file = SpriteFile_LoadPalette(&colours, files[3]);
    gOv014_PlayerPalettes[1] = file;
}
