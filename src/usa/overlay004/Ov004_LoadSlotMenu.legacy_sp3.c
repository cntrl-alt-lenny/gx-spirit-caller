#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PathName;

extern const PathName gOv004_PathYbBgStep21Ncl2;
extern const char gOv004_PathJbBgStep2Ncg2[];
extern const char gOv004_PathYbBgStep2Ncl2[];
extern const char gOv004_PathJb3WayNsc[];
extern void *gOv004_SlotMenuLitPalettes;

void Ov004_LoadSlotMenu(void) {
    PathName path = gOv004_PathYbBgStep21Ncl2;

    Ov004_LoadGraphics(gOv004_PathJbBgStep2Ncg2, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep2Ncl2, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb3WayNsc, GX_LoadBG2Scr);
    gOv004_SlotMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(path.name), 0, 4);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
