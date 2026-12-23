typedef unsigned short u16;

typedef struct {
    u16 x1;
    u16 y1;
    u16 x2;
    u16 y2;
} WindowRect;

static inline void setWnd0Position(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04000040 = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    *(volatile u16 *)0x04000044 = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void setWnd1Position(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04000042 = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    *(volatile u16 *)0x04000046 = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void setSubWnd0Position(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04001040 = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    *(volatile u16 *)0x04001044 = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

static inline void setSubWnd1Position(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04001042 = ((x1 << 8) & 0xff00) | (x2 & 0xff);
    *(volatile u16 *)0x04001046 = ((y1 << 8) & 0xff00) | (y2 & 0xff);
}

void func_ov004_021ff6d4(int engine, int window, const WindowRect *rect) {
    if (engine == 1) {
        if (window == 0) {
            setSubWnd0Position(rect->x1, rect->y1, rect->x2, rect->y2);
        } else {
            setSubWnd1Position(rect->x1, rect->y1, rect->x2, rect->y2);
        }
    } else {
        if (window == 0) {
            setWnd0Position(rect->x1, rect->y1, rect->x2, rect->y2);
        } else {
            setWnd1Position(rect->x1, rect->y1, rect->x2, rect->y2);
        }
    }
}
