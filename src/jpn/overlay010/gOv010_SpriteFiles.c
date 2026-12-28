#include "../game/ov010_core.h"

extern char gOv010_PathPartsNcgr[], gOv010_PathPartsNclr[], gOv010_PathPartsNanr[],
    gOv010_PathPartsNcer[];

char *gOv010_SpriteFiles[SPRITE_FILES] = {
    gOv010_PathPartsNcgr,
    gOv010_PathPartsNclr,
    gOv010_PathPartsNanr,
    gOv010_PathPartsNcer,
};
