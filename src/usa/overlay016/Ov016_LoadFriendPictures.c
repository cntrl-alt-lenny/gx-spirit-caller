#include "../game/ov016_core.h"

SpriteFiles gOv016_FriendSpriteFiles = {
    gOv016_NcerPath,
    gOv016_NanrPath,
    gOv016_NcgrPath,
    gOv016_NclrPath,
};

/* Loads the pictures of a friend: all parts, or one for somebody not met since the code was
 * typed: a record made from a code has no looks, and overlay 4 fills them in. */
void Ov016_LoadFriendPictures(FriendInfo *info, Friend *friend) {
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
        Ov016_LoadHair(info, &gOv016_FriendSpriteFiles);
        Ov016_LoadFace(info, &gOv016_FriendSpriteFiles);
        Ov016_LoadClothes(info, &gOv016_FriendSpriteFiles);
        Ov016_LoadDisk(info, &gOv016_FriendSpriteFiles);
        Ov016_LoadSpirit(info, &gOv016_FriendSpriteFiles);
    } else {
        void *colours;

        OS_SPrintf(gOv016_FriendSpriteFiles.ncer, gOv016_PathMisetteiNcer);
        OS_SPrintf(gOv016_FriendSpriteFiles.nanr, gOv016_PathMisetteiNanr);
        OS_SPrintf(gOv016_FriendSpriteFiles.ncgr, gOv016_PathMisetteiNcgr);
        OS_SPrintf(gOv016_FriendSpriteFiles.nclr, gOv016_PathMisetteiNclr);
        if (info->parts[PART_FACE].files[0] != 0) {
            SpriteSet_Free(info->parts[PART_FACE].animationBank, info->parts[PART_FACE].sprites,
                info->parts[PART_FACE].files);
            info->parts[PART_FACE].files[1] = 0;
            info->parts[PART_FACE].files[0] = 0;
        }
        Sprite_DoNothing();
        SpriteSet_Load(&info->parts[PART_FACE].animationBank, &info->parts[PART_FACE].cellBank,
            info->parts[PART_FACE].sprites, FACE_PICTURE_OFFSET,
            PART_FACE * EXTENDED_PALETTE_SIZE, ENGINE_MAIN, &gOv016_FriendSpriteFiles, 1, -1,
            info->parts[PART_FACE].files);
        gOv016_FriendInfoDestructor.palettes[PART_FACE] =
            SpriteFile_LoadPalette(&colours, gOv016_FriendSpriteFiles.nclr);
    }
}
