#include "ov004_wifi.h"

extern char gOv004_PathJbBgStep2Ncg3[];
extern char gOv004_PathYbBgStep2Ncl3[];
extern char gOv004_PathXb3MultiNsc[];

void Ov004_LoadUsbInsert(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep2Ncg3, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep2Ncl3, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb3MultiNsc, GX_LoadBG2Scr);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
