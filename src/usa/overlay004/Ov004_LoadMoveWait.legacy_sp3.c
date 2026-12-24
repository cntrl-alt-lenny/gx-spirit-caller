#include "ov004_wifi.h"

extern char gOv004_PathYb5MultiNsc7[];

void Ov004_LoadMoveWait(void) {
    Ov004_LoadGraphics(gOv004_PathYb5MultiNsc7, GX_LoadBG2Scr);
    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG0CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
