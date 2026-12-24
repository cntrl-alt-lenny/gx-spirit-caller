#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PathName;

extern const PathName gOv004_PathYbBgStep11Ncl;
extern const char gOv004_PathJbBgStep1Ncg2[];
extern const char gOv004_PathJbBgStep1Ncl2[];
extern const char gOv004_PathJb2MenuNsc[];
extern void *gOv004_TopMenuLitPalettes;

void Ov004_LoadTopMenu(void) {
    PathName path = gOv004_PathYbBgStep11Ncl;

    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncg2, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncl2, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb2MenuNsc, GX_LoadBG2Scr);
    gOv004_TopMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(path.name), 0, 4);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
