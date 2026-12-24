#include "../game/ov016_core.h"

/* Loads the pictures of the hair. The colours wait for the vertical blank. */
void Ov016_LoadHair(FriendInfo *info, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv016_PathHairNcer, info->hair);
    OS_SPrintf(paths->nanr, gOv016_PathHairNanr, info->hair);
    OS_SPrintf(paths->ncgr, gOv016_PathHairNcgr, info->hair);
    OS_SPrintf(paths->nclr, gOv016_PathHairNclr, info->hair);
    if (info->parts[PART_HAIR].files[0] != 0) {
        func_0201eee8(info->parts[PART_HAIR].animationBank, info->parts[PART_HAIR].sprites,
            info->parts[PART_HAIR].files);
        info->parts[PART_HAIR].files[1] = 0;
        info->parts[PART_HAIR].files[0] = 0;
    }
    func_0201e78c();
    func_0201ef3c(&info->parts[PART_HAIR].animationBank, &info->parts[PART_HAIR].cellBank,
        info->parts[PART_HAIR].sprites, 0, 0, ENGINE_MAIN, paths, 1, -1,
        info->parts[PART_HAIR].files);
    gOv016_FriendInfoDestructor.palettes[PART_HAIR] = func_0201ed90(&colours, paths->nclr);
}
