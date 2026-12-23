#include "../game/ov013_core.h"

/* Writes the position of BG1 of both screens. */
void Ov013_ScrollBackgrounds(void) {
    int y = gOv013_Scene.work.scrollY >> 12;
    int x = gOv013_Scene.work.scrollX >> 12;
    int offset = SCROLL_X(x) | SCROLL_Y(y);

    REG_BG1OFS = offset;
    REG_DB_BG1OFS = offset;
}
