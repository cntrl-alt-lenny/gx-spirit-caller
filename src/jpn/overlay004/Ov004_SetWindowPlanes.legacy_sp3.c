#include "ov004_wifi.h"

enum {
    WINDOW_0,
    WINDOW_1,
    WINDOW_SPRITES,
    WINDOW_OUTSIDE
};

static inline void SetBottomWindow0Layers(int planes, int effect) {
    u32 value = (REG_WININ & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WININ = (u16)value;
}

static inline void SetTopWindow0Layers(int planes, int effect) {
    u32 value = (REG_DB_WININ & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_DB_WININ = (u16)value;
}

static inline void SetBottomWindow1Layers(int planes, int effect) {
    u32 value = (REG_WININ & ~0x3f00) | (planes << 8);

    if (effect) {
        value |= 0x2000;
    }
    REG_WININ = (u16)value;
}

static inline void SetTopWindow1Layers(int planes, int effect) {
    u32 value = (REG_DB_WININ & ~0x3f00) | (planes << 8);

    if (effect) {
        value |= 0x2000;
    }
    REG_DB_WININ = (u16)value;
}

static inline void SetBottomSpriteWindowLayers(int planes, int effect) {
    u32 value = (REG_WINOUT & ~0x3f00) | (planes << 8);

    if (effect) {
        value |= 0x2000;
    }
    REG_WINOUT = (u16)value;
}

static inline void SetTopSpriteWindowLayers(int planes, int effect) {
    u32 value = (REG_DB_WINOUT & ~0x3f00) | (planes << 8);

    if (effect) {
        value |= 0x2000;
    }
    REG_DB_WINOUT = (u16)value;
}

static inline void SetBottomOutsideLayers(int planes, int effect) {
    u32 value = (REG_WINOUT & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WINOUT = (u16)value;
}

static inline void SetTopOutsideLayers(int planes, int effect) {
    u32 value = (REG_DB_WINOUT & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_DB_WINOUT = (u16)value;
}

/* Sets the layers seen in one of the hardware's windows, and whether colours are mixed there. */
void Ov004_SetWindowPlanes(int display, u32 window, int planes, int effect) {
    switch (window) {
    case WINDOW_0:
        if (display == UI_TOP) {
            SetTopWindow0Layers(planes, effect);
        } else {
            SetBottomWindow0Layers(planes, effect);
        }
        break;
    case WINDOW_1:
        if (display == UI_TOP) {
            SetTopWindow1Layers(planes, effect);
        } else {
            SetBottomWindow1Layers(planes, effect);
        }
        break;
    case WINDOW_SPRITES:
        if (display == UI_TOP) {
            SetTopSpriteWindowLayers(planes, effect);
        } else {
            SetBottomSpriteWindowLayers(planes, effect);
        }
        break;
    case WINDOW_OUTSIDE:
        if (display == UI_TOP) {
            SetTopOutsideLayers(planes, effect);
        } else {
            SetBottomOutsideLayers(planes, effect);
        }
        break;
    }
}
