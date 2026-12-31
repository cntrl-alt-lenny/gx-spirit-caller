#include "../game/ov019_core.h"

#define MAKE_PATHS(files, number, pathNcer, pathNanr, pathNcgr, pathNclr) \
    OS_SPrintf((files).ncer, pathNcer, number);                           \
    OS_SPrintf((files).nanr, pathNanr, number);                           \
    OS_SPrintf((files).ncgr, pathNcgr, number);                           \
    OS_SPrintf((files).nclr, pathNclr, number)

/* Loads the portrait of the duelist, and the spirit beside it. The colours go to video memory at
 * the next vertical blank. */
void Ov019_LoadPortraits(DuelistInfo *info) {
    char nclr[64], ncgr[64], nanr[64], ncer[64];
    SpriteFiles files = { ncer, nanr, ncgr, nclr };
    void *colours;
    int portrait = Ov019_GetPortrait(info);

    if (portrait == DUELIST_DON_ZALOOG) {
        /* There is a Japanese picture and one for the other languages. */
        if (gSave.language == LANGUAGE_JAPANESE) {
            MAKE_PATHS(files, portrait, gOv019_PathBustupJNcer, gOv019_PathBustupJNanr,
                gOv019_PathBustupJNcgr, gOv019_PathBustupJNclr);
        } else {
            MAKE_PATHS(files, portrait, gOv019_PathBustupENcer, gOv019_PathBustupENanr,
                gOv019_PathBustupENcgr, gOv019_PathBustupENclr);
        }
    } else {
        MAKE_PATHS(files, portrait, gOv019_PathBustupNcer, gOv019_PathBustupNanr,
            gOv019_PathBustupNcgr, gOv019_PathBustupNclr);
    }

    if (info->portrait.files[0] != 0) {
        SpriteSet_Free(info->portrait.animationBank, info->portrait.sprites, info->portrait.files);
        info->portrait.files[1] = 0;
        info->portrait.files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->portrait.animationBank, &info->portrait.cellBank, info->portrait.sprites,
        PORTRAIT_PICTURE_OFFSET, 1, ENGINE_MAIN, &files, 1, -1, info->portrait.files);
    gOv019_PortraitPalettes[0] = SpriteFile_LoadPalette(&colours, files.nclr);
    info->portraitChanged = 0;

    if (Ov019_HasSpirit(info, portrait) == 0) {
        return;
    }
    switch (portrait) {
    case DUELIST_JADEN:
        MAKE_PATHS(files, DUELIST_WINGED_KURIBOH, gOv019_PathBustupNcer, gOv019_PathBustupNanr,
            gOv019_PathBustupNcgr, gOv019_PathBustupNclr);
        break;
    case DUELIST_CHAZZ_2:
        MAKE_PATHS(files, DUELIST_OJAMA_YELLOW, gOv019_PathBustupNcer, gOv019_PathBustupNanr,
            gOv019_PathBustupNcgr, gOv019_PathBustupNclr);
        break;
    default:
        return;
    }
    if (info->spirit.files[0] != 0) {
        SpriteSet_Free(info->spirit.animationBank, info->spirit.sprites, info->spirit.files);
        info->spirit.files[1] = 0;
        info->spirit.files[0] = 0;
    }
    Sprite_DoNothing();
    SpriteSet_Load(&info->spirit.animationBank, &info->spirit.cellBank, info->spirit.sprites, 0, 0,
        ENGINE_MAIN, &files, 1, -1, info->spirit.files);
    gOv019_PortraitPalettes[1] = SpriteFile_LoadPalette(&colours, files.nclr);
}
