#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep3Ncg6[];
extern char gOv004_PathYbBgStep3Ncl6[];
extern char gOv004_PathXb4MultiNsc7[];

void Ov004_LoadAccessPointSearch(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg6, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl6, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4MultiNsc7, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
