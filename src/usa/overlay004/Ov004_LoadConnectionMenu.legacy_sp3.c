#include "ov004_wifi.h"

typedef struct {
    char text[0x16];
} Ov004Path_021f4f98;

extern Ov004Path_021f4f98 gOv004_PathYbBgStep11Ncl2;
extern char gOv004_PathYbObjWayNcl[];
extern char gOv004_PathJbBgStep1Ncg3[];
extern char gOv004_PathJbBgStep1Ncl3[];
extern char gOv004_PathJb2ApNsc[];

void Ov004_LoadConnectionMenu(void) {
    Ov004Path_021f4f98 path = gOv004_PathYbBgStep11Ncl2;

    Ov004_LoadGraphics(gOv004_PathYbObjWayNcl, GX_LoadOBJPltt);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncg3, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncl3, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb2ApNsc, GX_LoadBG2Scr);
    gOv004_ConnectionMenu->litPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(path.text), 0, 4);
    Ov004_ShowLayers(UI_TOP, UI_OBJ);
    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
