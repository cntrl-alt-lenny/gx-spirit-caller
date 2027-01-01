#include "game/ov003_core.h"

#define WRITE_PATHS(ncerFormat, nanrFormat, ncgrFormat, nclrFormat, number) \
    OS_SPrintf(paths.ncer, ncerFormat, number); \
    OS_SPrintf(paths.nanr, nanrFormat, number); \
    OS_SPrintf(paths.ncgr, ncgrFormat, number); \
    OS_SPrintf(paths.nclr, nclrFormat, number)
#define WRITE_BUSTUP_PATHS(number) \
    WRITE_PATHS(gOv003_BustupNcerFormat, gOv003_BustupNanrFormat, gOv003_BustupNcgrFormat, \
        gOv003_BustupNclrFormat, number)

/* A picture in /Bustup has the number of the duelist, or this + the number of the spirit. */
#define BUSTUP_SPIRITS 75

/* Loads the parts of a player from the looks, or the picture of a duelist. */
void Ov003_LoadFigure(Janken *janken, int side) {
    char buffers[4][64];
    SpriteFiles paths;
    u32 looks;
    int index;
    u32 part;

    index = SIDE_INDEX(side);
    paths.ncer = buffers[0];
    paths.nanr = buffers[1];
    paths.ncgr = buffers[2];
    paths.nclr = buffers[3];
    Sprite_DoNothing();
    if (gSharedState_DuelistIds[index] == 0) {
        if (side != SIDE_PLAYER) {
            looks = gSharedState.opponentLooks;
        } else {
            looks = gSave.looks;
        }
        part = (looks & LOOKS_HAIR) >> 0;
        WRITE_PATHS(gOv003_HairNcerFormat, gOv003_HairNanrFormat, gOv003_HairNcgrFormat,
            gOv003_HairNclrFormat, part);
        Ov003_LoadFigurePart(janken, side, PART_HAIR, &paths);
        part = (looks & LOOKS_FACE) >> LOOKS_FACE_SHIFT;
        WRITE_PATHS(gOv003_FaceNcerFormat, gOv003_FaceNanrFormat, gOv003_FaceNcgrFormat,
            gOv003_FaceNclrFormat, part);
        Ov003_LoadFigurePart(janken, side, PART_FACE, &paths);
        part = (looks & LOOKS_CLOTHES) >> LOOKS_CLOTHES_SHIFT;
        WRITE_PATHS(gOv003_WearNcerFormat, gOv003_WearNanrFormat, gOv003_WearNcgrFormat,
            gOv003_WearNclrFormat, part);
        Ov003_LoadFigurePart(janken, side, PART_CLOTHES, &paths);
        /* With clothes 6 and 11 the figure has no duel disk. */
        if (part != 6 && part != 11) {
            part = (looks & LOOKS_DISK) >> LOOKS_DISK_SHIFT;
            WRITE_PATHS(gOv003_DiskNcerFormat, gOv003_DiskNanrFormat, gOv003_DiskNcgrFormat,
                gOv003_DiskNclrFormat, part);
            Ov003_LoadFigurePart(janken, side, PART_DISK, &paths);
        }
        part = (looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
        if (part == 0) {
            return;
        }
        WRITE_BUSTUP_PATHS(part + BUSTUP_SPIRITS);
        Ov003_LoadFigurePart(janken, side, PART_SPIRIT, &paths);
    } else {
        if (gSharedState_DuelistIds[index] == DUELIST_DON_ZALOOG) {
            if (gSave.language == LANGUAGE_JAPANESE) {
                WRITE_PATHS(gOv003_BustupJNcerFormat, gOv003_BustupJNanrFormat,
                    gOv003_BustupJNcgrFormat, gOv003_BustupJNclrFormat, DUELIST_DON_ZALOOG);
            } else {
                WRITE_PATHS(gOv003_BustupENcerFormat, gOv003_BustupENanrFormat,
                    gOv003_BustupENcgrFormat, gOv003_BustupENclrFormat, DUELIST_DON_ZALOOG);
            }
        } else {
            WRITE_BUSTUP_PATHS(gSharedState_DuelistIds[index]);
        }
        Ov003_LoadFigurePart(janken, side, PART_HAIR, &paths);  /* the first part: all of it */
        if (!Ov003_HasSpirit(janken, gSharedState_DuelistIds[index])) {
            return;
        }
        switch (gSharedState_DuelistIds[index]) {
        case DUELIST_JADEN:
            WRITE_BUSTUP_PATHS(DUELIST_WINGED_KURIBOH);
            Ov003_LoadFigurePart(janken, side, PART_SPIRIT, &paths);
            break;
        case DUELIST_CHAZZ_2:
            WRITE_BUSTUP_PATHS(DUELIST_OJAMA_YELLOW);
            Ov003_LoadFigurePart(janken, side, PART_SPIRIT, &paths);
            break;
        }
    }
}
