/* func_ov004_021ff568: set the visible-plane mask (plus the colour-effect bit)
 * of one hardware window on the main or sub 2D engine. */

typedef unsigned short u16;
typedef unsigned int u32;

#define REG_G2_WININ (*(volatile u16 *)0x04000048)
#define REG_G2_WINOUT (*(volatile u16 *)0x0400004a)
#define REG_G2S_WININ (*(volatile u16 *)0x04001048)
#define REG_G2S_WINOUT (*(volatile u16 *)0x0400104a)

static inline void G2_SetWnd0InsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2_WININ & ~0x3f) | wnd;
    if (effect)
        tmp |= 0x20;
    REG_G2_WININ = (u16)tmp;
}

static inline void G2S_SetWnd0InsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2S_WININ & ~0x3f) | wnd;
    if (effect)
        tmp |= 0x20;
    REG_G2S_WININ = (u16)tmp;
}

static inline void G2_SetWnd1InsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2_WININ & ~0x3f00) | (wnd << 8);
    if (effect)
        tmp |= 0x2000;
    REG_G2_WININ = (u16)tmp;
}

static inline void G2S_SetWnd1InsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2S_WININ & ~0x3f00) | (wnd << 8);
    if (effect)
        tmp |= 0x2000;
    REG_G2S_WININ = (u16)tmp;
}

static inline void G2_SetWndObjInsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2_WINOUT & ~0x3f00) | (wnd << 8);
    if (effect)
        tmp |= 0x2000;
    REG_G2_WINOUT = (u16)tmp;
}

static inline void G2S_SetWndObjInsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2S_WINOUT & ~0x3f00) | (wnd << 8);
    if (effect)
        tmp |= 0x2000;
    REG_G2S_WINOUT = (u16)tmp;
}

static inline void G2_SetWndOutsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2_WINOUT & ~0x3f) | wnd;
    if (effect)
        tmp |= 0x20;
    REG_G2_WINOUT = (u16)tmp;
}

static inline void G2S_SetWndOutsidePlane(int wnd, int effect) {
    u32 tmp = (REG_G2S_WINOUT & ~0x3f) | wnd;
    if (effect)
        tmp |= 0x20;
    REG_G2S_WINOUT = (u16)tmp;
}

void func_ov004_021ff568(int engine, u32 window, int planes, int effect) {
    switch (window) {
    case 0:
        if (engine == 1)
            G2S_SetWnd0InsidePlane(planes, effect);
        else
            G2_SetWnd0InsidePlane(planes, effect);
        break;
    case 1:
        if (engine == 1)
            G2S_SetWnd1InsidePlane(planes, effect);
        else
            G2_SetWnd1InsidePlane(planes, effect);
        break;
    case 2:
        if (engine == 1)
            G2S_SetWndObjInsidePlane(planes, effect);
        else
            G2_SetWndObjInsidePlane(planes, effect);
        break;
    case 3:
        if (engine == 1)
            G2S_SetWndOutsidePlane(planes, effect);
        else
            G2_SetWndOutsidePlane(planes, effect);
        break;
    }
}
