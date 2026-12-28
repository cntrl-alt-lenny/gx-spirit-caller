#include "../game/ov016_core.h"

/* Loads the pictures of the clothes. The colours wait for the vertical blank. */
void Ov016_LoadClothes(FriendInfo *info, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv016_PathWearNcer, info->clothes);
    OS_SPrintf(paths->nanr, gOv016_PathWearNanr, info->clothes);
    OS_SPrintf(paths->ncgr, gOv016_PathWearNcgr, info->clothes);
    OS_SPrintf(paths->nclr, gOv016_PathWearNclr, info->clothes);
    if (info->parts[PART_CLOTHES].files[0] != 0) {
        SpriteSet_Free(info->parts[PART_CLOTHES].animationBank, info->parts[PART_CLOTHES].sprites,
            info->parts[PART_CLOTHES].files);
        info->parts[PART_CLOTHES].files[1] = 0;
        info->parts[PART_CLOTHES].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->parts[PART_CLOTHES].animationBank, &info->parts[PART_CLOTHES].cellBank,
        info->parts[PART_CLOTHES].sprites, CLOTHES_PICTURE_OFFSET,
        PART_CLOTHES * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, paths, 1, -1,
        info->parts[PART_CLOTHES].files);
    gOv016_FriendInfoDestructor.palettes[PART_CLOTHES] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
