#include "game/ov016_core.h"

SpriteFiles data_ov016_021b940c = {
    gOv016_NcerPath,
    gOv016_NanrPath,
    gOv016_NcgrPath,
    gOv016_NclrPath,
};

/* Loads the pictures of a friend: all parts, or one for somebody not met since the code was
 * typed: a record made from a code has no looks, and overlay 4 fills them in. */
void func_ov016_021b8774(FriendInfo *info, Friend *friend) {
    if (friend->looks != 0) {
        int i;
        char **palettes = gOv016_FriendPalettes;

        for (i = 0; i < PARTS; i++) {
            if (palettes[i] != 0) {
                Task_InvokeLocked(palettes[i]);
            }
            palettes[i] = 0;
        }
        info->hair = friend->looks & LOOKS_HAIR;
        info->face = (friend->looks & LOOKS_FACE) >> LOOKS_FACE_SHIFT;
        info->clothes = (friend->looks & LOOKS_CLOTHES) >> LOOKS_CLOTHES_SHIFT;
        info->disk = (friend->looks & LOOKS_DISK) >> LOOKS_DISK_SHIFT;
        info->spirit = (friend->looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
        info->title = (friend->looks & LOOKS_TITLE) >> LOOKS_TITLE_SHIFT;
        Ov016_LoadHair(info, &data_ov016_021b940c);
        Ov016_LoadFace(info, &data_ov016_021b940c);
        Ov016_LoadClothes(info, &data_ov016_021b940c);
        Ov016_LoadDisk(info, &data_ov016_021b940c);
        Ov016_LoadSpirit(info, &data_ov016_021b940c);
    } else {
        void *colours;

        OS_SPrintf(data_ov016_021b940c.ncer, gOv016_PathMisetteiNcer);
        OS_SPrintf(data_ov016_021b940c.nanr, gOv016_PathMisetteiNanr);
        OS_SPrintf(data_ov016_021b940c.ncgr, gOv016_PathMisetteiNcgr);
        OS_SPrintf(data_ov016_021b940c.nclr, gOv016_PathMisetteiNclr);
        if (info->parts[PART_FACE].files[0] != 0) {
            SpriteSet_Free(info->parts[PART_FACE].animationBank, info->parts[PART_FACE].sprites,
                info->parts[PART_FACE].files);
            info->parts[PART_FACE].files[1] = 0;
            info->parts[PART_FACE].files[0] = 0;
        }
        func_0201e7e0();
        SpriteSet_Load(&info->parts[PART_FACE].animationBank, &info->parts[PART_FACE].cellBank,
            info->parts[PART_FACE].sprites, FACE_PICTURE_OFFSET,
            PART_FACE * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, &data_ov016_021b940c, 1, -1,
            info->parts[PART_FACE].files);
        gOv016_FriendInfoDestructor.palettes[PART_FACE] =
            SpriteFile_LoadPalette(&colours, data_ov016_021b940c.nclr);
    }
}
