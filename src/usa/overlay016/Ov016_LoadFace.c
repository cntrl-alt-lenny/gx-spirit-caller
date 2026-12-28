#include "../game/ov016_core.h"

/* Loads the pictures of the face. The colours wait for the vertical blank. */
void Ov016_LoadFace(FriendInfo *info, SpriteFiles *paths) {
    void *colours;

    OS_SPrintf(paths->ncer, gOv016_PathFaceNcer, info->face);
    OS_SPrintf(paths->nanr, gOv016_PathFaceNanr, info->face);
    OS_SPrintf(paths->ncgr, gOv016_PathFaceNcgr, info->face);
    OS_SPrintf(paths->nclr, gOv016_PathFaceNclr, info->face);
    if (info->parts[PART_FACE].files[0] != 0) {
        SpriteSet_Free(info->parts[PART_FACE].animationBank, info->parts[PART_FACE].sprites,
            info->parts[PART_FACE].files);
        info->parts[PART_FACE].files[1] = 0;
        info->parts[PART_FACE].files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->parts[PART_FACE].animationBank, &info->parts[PART_FACE].cellBank,
        info->parts[PART_FACE].sprites, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, paths, 1, -1, info->parts[PART_FACE].files);
    gOv016_FriendInfoDestructor.palettes[PART_FACE] = SpriteFile_LoadPalette(&colours, paths->nclr);
}
