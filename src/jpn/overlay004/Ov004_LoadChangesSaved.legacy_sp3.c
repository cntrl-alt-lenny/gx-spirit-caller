#include "../game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_LoadChangesSaved(void) {
    Ov004_LoadGraphics(gOv004_PathJbBgStep3Ncg4, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep3Ncl4, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathXb4NoneNsc, GX_LoadBG2Scr);
    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
