#include "../game/ov017_core.h"

/* Loads the pictures of the duel disk. The colours go to video memory at the next vertical
 * blank. */
void Ov017_LoadDisk(ClosetPlayer *player, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv017_PathDiskNcer, player->disk);
    OS_SPrintf(paths->nanr, gOv017_PathDiskNanr, player->disk);
    OS_SPrintf(paths->ncgr, gOv017_PathDiskNcgr, player->disk);
    OS_SPrintf(paths->nclr, gOv017_PathDiskNclr, player->disk);
    if (player->parts[PART_DISK].files[0] != 0) {
        SpriteSet_Free(player->parts[PART_DISK].animationBank, player->parts[PART_DISK].sprites,
            player->parts[PART_DISK].files);
        player->parts[PART_DISK].files[1] = 0;
        player->parts[PART_DISK].files[0] = 0;
    }
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&player->parts[PART_DISK].animationBank, &player->parts[PART_DISK].cellBank,
        player->parts[PART_DISK].sprites, DISK_PICTURE_OFFSET,
        PART_DISK * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, paths, 1, -1,
        player->parts[PART_DISK].files);
    gOv017_PlayerPalettes[1] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
