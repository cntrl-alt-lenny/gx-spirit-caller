#include "../game/ov006_core.h"

#define TILE_SIZE_256 (2 * TILE_SIZE)           /* with 256 colours */

int Ov006_InitDragLayer(Drag *drag) {
    REG_DB_BG2CNT = REG_DB_BG2CNT & ~BGCNT_PRIORITY;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(4) | BG_256_COLOURS);
    REG_DB_BG2OFS = SCROLL_X(-drag->x) | SCROLL_Y(-drag->y);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), 129 * TILE_SIZE_256);
    return 1;
}
