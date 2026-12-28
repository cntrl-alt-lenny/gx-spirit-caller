#include "../game/ov014_core.h"

/* Loads the sprites of the character: hair, face, clothes and duel disk. The first time each of
 * them is number 1; clothes and disk always are, and their paths have that number in them. */
int Ov014_InitPlayer(CharaMakePlayer *player) {
    char paths[4][PATH_SIZE];
    char *files[4];                 /* a SpriteFiles, filled in a loop */

    gOv014_PlayerPalettes[1] = 0;
    gOv014_PlayerPalettes[0] = 0;
    if (!player->started) {
        MIi_CpuClearFast(0, &gOv014_Player, sizeof(gOv014_Player));
        player->hair = 1;
        player->face = 1;
        player->clothes = 1;
        player->disk = 1;
    }
    player->started = 1;

    OS_SPrintf(paths[0], gOv014_PathHairNcer, player->hair);
    OS_SPrintf(paths[1], gOv014_PathHairNanr, player->hair);
    OS_SPrintf(paths[2], gOv014_PathHairNcgr, player->hair);
    OS_SPrintf(paths[3], gOv014_PathHairNclr, player->hair);
    for (int i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_HAIR].animationBank, &player->parts[PART_HAIR].cellBank,
        &player->parts[PART_HAIR].sprite, 0, 0, ENGINE_MAIN, (SpriteFiles *)files, 1,
        EXTENDED_PALETTE_SIZE, player->parts[PART_HAIR].files);

    OS_SPrintf(paths[0], gOv014_PathFaceNcer, player->face);
    OS_SPrintf(paths[1], gOv014_PathFaceNanr, player->face);
    OS_SPrintf(paths[2], gOv014_PathFaceNcgr, player->face);
    OS_SPrintf(paths[3], (char *)gOv014_PathFaceNclr, player->face);
    for (int i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_FACE].animationBank, &player->parts[PART_FACE].cellBank,
        &player->parts[PART_FACE].sprite, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, (SpriteFiles *)files, 1, EXTENDED_PALETTE_SIZE,
        player->parts[PART_FACE].files);

    OS_SPrintf(paths[0], gOv014_PathWearNcer);
    OS_SPrintf(paths[1], gOv014_PathWearNanr);
    OS_SPrintf(paths[2], gOv014_PathWearNcgr);
    OS_SPrintf(paths[3], gOv014_PathWearNclr);
    player->clothes = 1;
    for (int i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_CLOTHES].animationBank, &player->parts[PART_CLOTHES].cellBank,
        &player->parts[PART_CLOTHES].sprite, CLOTHES_PICTURE_OFFSET,
        PART_CLOTHES * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, (SpriteFiles *)files, 1,
        EXTENDED_PALETTE_SIZE, player->parts[PART_CLOTHES].files);

    OS_SPrintf(paths[0], gOv014_PathDiskNcer);
    OS_SPrintf(paths[1], gOv014_PathDiskNanr);
    OS_SPrintf(paths[2], gOv014_PathDiskNcgr);
    OS_SPrintf(paths[3], gOv014_PathDiskNclr);
    player->disk = 1;
    for (int i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    Sprite_DoNothing();
    SpriteSet_Load(&player->parts[PART_DISK].animationBank, &player->parts[PART_DISK].cellBank,
        &player->parts[PART_DISK].sprite, DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, (SpriteFiles *)files, 1, EXTENDED_PALETTE_SIZE,
        player->parts[PART_DISK].files);
    VBlank_SetCallback(Ov014_SendPlayerPalettes);
    return 1;
}
