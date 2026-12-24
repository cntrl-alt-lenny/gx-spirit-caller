#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep3Ncg[];
extern char gOv004_PathYbBgStep3Ncl[];
extern char gOv004_PathXb4MultiNsc[];

void Ov004_LoadAossSearch(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4MultiNsc, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
