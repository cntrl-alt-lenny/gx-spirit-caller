#include "ov004_wifi.h"

extern char gOv004_PathYbObjKbNcl2[];
extern char gOv004_PathJbBgStep3Ncg3[];
extern char gOv004_PathYbBgStep3Ncl3[];
extern char gOv004_PathXb4EditAddrNsc[];

void Ov004_LoadAddressEntry(void) {
    Ov004_LoadGraphics(gOv004_PathYbObjKbNcl2, GX_LoadOBJPltt);
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg3, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl3, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4EditAddrNsc, GX_LoadBG2Scr);
    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 2);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
