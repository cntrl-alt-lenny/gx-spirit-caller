#include "../game/ov016_core.h"

/* Loads the pictures of the spirit, if there is one. The colours wait for the vertical blank. */
void Ov016_LoadSpirit(FriendInfo *info, SpriteFiles *paths) {
    void *colours;

    if (info->spirit == 0) {
        return;
    }
    OS_SPrintf(paths->ncer, gOv016_PathBustupNcer, info->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->nanr, gOv016_PathBustupNanr, info->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->ncgr, gOv016_PathBustupNcgr, info->spirit + SPIRIT_PORTRAITS);
    OS_SPrintf(paths->nclr, gOv016_PathBustupNclr, info->spirit + SPIRIT_PORTRAITS);
    if (info->parts[PART_SPIRIT].files[0] != 0) {
        SpriteSet_Free(info->parts[PART_SPIRIT].animationBank, info->parts[PART_SPIRIT].sprites,
            info->parts[PART_SPIRIT].files);
        info->parts[PART_SPIRIT].files[1] = 0;
        info->parts[PART_SPIRIT].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->parts[PART_SPIRIT].animationBank, &info->parts[PART_SPIRIT].cellBank,
        info->parts[PART_SPIRIT].sprites, SPIRIT_PICTURE_OFFSET,
        PART_SPIRIT * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, paths, 1, -1,
        info->parts[PART_SPIRIT].files);
    gOv016_FriendInfoDestructor.palettes[PART_SPIRIT] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
