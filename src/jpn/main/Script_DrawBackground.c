#include "../game/script_objects.h"

extern int Script_StepBackgroundPalette(ScriptBackground *background);

int Script_DrawBackground(ScriptBackground *background) {
    int x, y;

    if (!background->active) {
        return 1;
    }
    x = -(background->pos.x >> 4);
    y = -(background->pos.y >> 4);
    switch (background->layer) {
    case 0:
        REG_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 1:
        REG_BG1OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 2:
        REG_BG2OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 3:
        REG_BG3OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 4:
        REG_DB_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 5:
        REG_DB_BG1OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 6:
        REG_DB_BG2OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case 7:
        REG_DB_BG3OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    }
    if (background->paletteFading && background->paletteBuffer) {
        Script_StepBackgroundPalette(background);
    }
    return 1;
}
