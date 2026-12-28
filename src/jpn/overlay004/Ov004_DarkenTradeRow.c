#include "../game/ov004_core.h"

/* The half of the screen without the cursor. */
void Ov004_DarkenTradeRow(int isOn) {
    ConnectScene *scene = &gOv004_Scene;

    if (isOn) {
        REG_DB_WININ = (REG_DB_WININ & ~WINDOW_0_MASK) | ALL_PLANES | WINDOW_EFFECTS;
        REG_DB_WINOUT = (REG_DB_WINOUT & ~WINOUT_OUTSIDE_MASK) | ALL_PLANES;
        if (scene->cursorRow == TRADE_ROW_THEIRS) {
            REG_DB_WIN0H = WINDOW_LIMITS(1, 255);
            REG_DB_WIN0V = WINDOW_LIMITS(100, SCREEN_HEIGHT);
        } else {
            REG_DB_WIN0H = WINDOW_LIMITS(1, 255);
            REG_DB_WIN0V = WINDOW_LIMITS(0, 76);
        }
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG1 | PLANE_BG2, -8);
    } else {
        REG_DB_DISPCNT &= ~WINDOWS_MASK;
        REG_DB_BLDCNT = 0;
    }
}
