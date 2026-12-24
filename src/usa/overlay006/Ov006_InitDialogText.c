#include "../game/ov006_core.h"

int Ov006_InitDialogText(Dialog *dialog) {
    REG_DB_BG2CNT = REG_DB_BG2CNT & ~BGCNT_PRIORITY;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(4));
    REG_DB_BG2OFS = SCROLL_X(-dialog->x) | SCROLL_Y(-dialog->y);
    return 1;
}
