#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep3Ncg7[];
extern char gOv004_PathYbBgStep3Ncl7[];
extern char gOv004_PathXb4MultiNsc8[];

void Ov004_LoadConnectionTest(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg7, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl7, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4MultiNsc8, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
