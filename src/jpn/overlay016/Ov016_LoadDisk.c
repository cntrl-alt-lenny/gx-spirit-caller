#include "../game/ov016_core.h"

/* Loads the pictures of the duel disk. The colours wait for the vertical blank. */
void Ov016_LoadDisk(FriendInfo *info, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv016_PathDiskNcer, info->disk);
    OS_SPrintf(paths->nanr, gOv016_PathDiskNanr, info->disk);
    OS_SPrintf(paths->ncgr, gOv016_PathDiskNcgr, info->disk);
    OS_SPrintf(paths->nclr, gOv016_PathDiskNclr, info->disk);
    if (info->parts[PART_DISK].files[0] != 0) {
        SpriteSet_Free(info->parts[PART_DISK].animationBank, info->parts[PART_DISK].sprites,
            info->parts[PART_DISK].files);
        info->parts[PART_DISK].files[1] = 0;
        info->parts[PART_DISK].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->parts[PART_DISK].animationBank, &info->parts[PART_DISK].cellBank,
        info->parts[PART_DISK].sprites, DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, paths, 1, -1, info->parts[PART_DISK].files);
    gOv016_FriendInfoDestructor.palettes[PART_DISK] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
