#include "../game/ov006_core.h"

int Ov006_InitPopupWindow(Popup *popup) {
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(2)) | BG_SLOT_PLUS_2;
    return 1;
}
