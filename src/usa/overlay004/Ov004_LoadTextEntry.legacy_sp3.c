#include "ov004_wifi.h"

extern char gOv004_PathYbObjKbNcl[];
extern char gOv004_PathJbBgStep3Ncg2[];
extern char gOv004_PathYbBgStep3Ncl2[];
extern char gOv004_PathXb4EditNsc[];

void Ov004_LoadTextEntry(void) {
    Ov004_LoadGraphics(gOv004_PathYbObjKbNcl, GX_LoadOBJPltt);
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg2, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl2, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4EditNsc, GX_LoadBG2Scr);
    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 2);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
