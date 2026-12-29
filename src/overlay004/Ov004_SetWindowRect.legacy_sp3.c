#include "ov004_wifi.h"

static inline void SetBottomWindow0Bounds(int left, int top, int right, int bottom) {
    REG_WIN0H = ((left << 8) & 0xff00) | (right & 0xff);
    REG_WIN0V = ((top << 8) & 0xff00) | (bottom & 0xff);
}

static inline void SetBottomWindow1Bounds(int left, int top, int right, int bottom) {
    REG_WIN1H = ((left << 8) & 0xff00) | (right & 0xff);
    REG_WIN1V = ((top << 8) & 0xff00) | (bottom & 0xff);
}

static inline void SetTopWindow0Bounds(int left, int top, int right, int bottom) {
    REG_DB_WIN0H = ((left << 8) & 0xff00) | (right & 0xff);
    REG_DB_WIN0V = ((top << 8) & 0xff00) | (bottom & 0xff);
}

static inline void SetTopWindow1Bounds(int left, int top, int right, int bottom) {
    REG_DB_WIN1H = ((left << 8) & 0xff00) | (right & 0xff);
    REG_DB_WIN1V = ((top << 8) & 0xff00) | (bottom & 0xff);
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
