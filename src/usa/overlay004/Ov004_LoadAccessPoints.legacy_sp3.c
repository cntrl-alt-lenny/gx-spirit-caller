#include "ov004_wifi.h"
#include <nitro/gx_load.h>

typedef struct {
    char name[25];
} MapPath;

typedef struct {
    char name[22];
} LitPalettePath;

extern const LitPalettePath gOv004_PathYbBgStep31Ncl;
extern const MapPath gOv004_PathXb4ApListBackNsc;
extern const char gOv004_PathJb4ApListNsc[];

void Ov004_LoadAccessPoints(void) {
    MapPath map = gOv004_PathXb4ApListBackNsc;
    LitPalettePath litPalette = gOv004_PathYbBgStep31Ncl;

    Ov004_LoadGraphics(gOv004_PathJb4ApListNsc, GX_LoadBG3Scr);
    gOv004_AccessPoints->map = Ov004_LoadFile(Ov004_GetLanguagePath(map.name), 0, 4);
    Ov004_CreateMap(gOv004_AccessPoints->map);
    Ov004_MarkMapDirty();
    gOv004_AccessPoints->litPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(litPalette.name), 0, 4);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 2);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
    SET_BG_PRIORITY(REG_BG3CNT, 2);
}
