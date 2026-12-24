#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep3Ncg8[];
extern char gOv004_PathYbBgStep3Ncl8[];
extern char gOv004_PathJb4UsbNsc[];

void Ov004_LoadUsbGrant(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg8, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl8, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb4UsbNsc, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
