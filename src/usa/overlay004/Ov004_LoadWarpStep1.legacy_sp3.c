#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep3Ncg5[];
extern char gOv004_PathYbBgStep3Ncl5[];
extern char gOv004_PathXb4MultiNsc6[];

void Ov004_LoadWarpStep1(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg5, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl5, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4MultiNsc6, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
