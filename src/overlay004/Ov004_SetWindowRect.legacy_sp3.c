#include "ov004_wifi.h"

static inline void SetBottomWindow0Bounds(int x1, int y1, int x2, int y2) {
    REG_WIN0H = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    REG_WIN0V = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void SetBottomWindow1Bounds(int x1, int y1, int x2, int y2) {
    REG_WIN1H = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    REG_WIN1V = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void SetTopWindow0Bounds(int x1, int y1, int x2, int y2) {
    REG_DB_WIN0H = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    REG_DB_WIN0V = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void SetTopWindow1Bounds(int x1, int y1, int x2, int y2) {
    REG_DB_WIN1H = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    REG_DB_WIN1V = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

void Ov004_SetWindowRect(int display, int window, const UiRect *rect) {
    if (display == UI_TOP) {
        if (window == 0) {
            SetTopWindow0Bounds(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            SetTopWindow1Bounds(rect->left, rect->top, rect->right, rect->bottom);
        }
    } else {
        if (window == 0) {
            SetBottomWindow0Bounds(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            SetBottomWindow1Bounds(rect->left, rect->top, rect->right, rect->bottom);
        }
    }
}
