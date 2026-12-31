#include "../game/graphics_file.h"

void Layer_SetScroll(u32 layer, u32 x, u32 y) {
    switch (layer) {
    case LAYER_BG0:
        REG_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_BG1:
        REG_BG1OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_BG2:
        REG_BG2OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_BG3:
        REG_BG3OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_DB_BG0:
        REG_DB_BG0OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_DB_BG1:
        REG_DB_BG1OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_DB_BG2:
        REG_DB_BG2OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    case LAYER_DB_BG3:
        REG_DB_BG3OFS = SCROLL_X(x) | SCROLL_Y(y);
        break;
    }
}
