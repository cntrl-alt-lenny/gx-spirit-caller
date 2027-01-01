#include "game/ov000_story.h"

#define WINDOW_EDGES(first, last) ((((first) << 8) & 0xff00) | ((last) & 0xff))

void Ov000_WriteScreenWindow(int screen, int window, int inside, int outside) {
    ScreenRect rect = gOv000_ScreenWindows[screen].windows[window].rect;

    switch (screen) {
    case SCREEN_MAIN:
        switch (window) {
        case 0:
            REG_WININ = (REG_WININ & ~0x3f) | inside | WINDOW_EFFECTS;
            REG_WIN0H = WINDOW_EDGES(rect.left, rect.right);
            REG_WIN0V = WINDOW_EDGES(rect.top, rect.bottom);
            break;
        case 1:
            REG_WININ = (REG_WININ & ~0x3f00) | (inside << 8) | (WINDOW_EFFECTS << 8);
            REG_WIN1H = WINDOW_EDGES(rect.left, rect.right);
            REG_WIN1V = WINDOW_EDGES(rect.top, rect.bottom);
            break;
        }
        REG_WINOUT = (REG_WINOUT & ~0x3f) | outside | WINDOW_EFFECTS;
        break;
    case SCREEN_SUB:
        switch (window) {
        case 0:
            REG_DB_WININ = (REG_DB_WININ & ~0x3f) | inside | WINDOW_EFFECTS;
            REG_DB_WIN0H = WINDOW_EDGES(rect.left, rect.right);
            REG_DB_WIN0V = WINDOW_EDGES(rect.top, rect.bottom);
            break;
        case 1:
            REG_DB_WININ = (REG_DB_WININ & ~0x3f00) | (inside << 8) | (WINDOW_EFFECTS << 8);
            REG_DB_WIN1H = WINDOW_EDGES(rect.left, rect.right);
            REG_DB_WIN1V = WINDOW_EDGES(rect.top, rect.bottom);
            break;
        }
        REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f) | outside | WINDOW_EFFECTS;
        break;
    }
}
