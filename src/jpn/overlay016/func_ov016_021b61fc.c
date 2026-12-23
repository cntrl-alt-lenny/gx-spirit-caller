typedef unsigned short u16;
typedef struct { u16 x, y; unsigned char width, height; u16 cellW, cellH; } Ov016Rect;
typedef struct { int mode, f4, f8, fc, f10, f14, zoneState, tick; } Ov005CardListAnim;
typedef struct { int a, b, count, first, cursor; } Ov016List;
struct Mode { unsigned int pad; unsigned int mode : 3; unsigned int other : 29; };
extern int func_ov016_021b7ed4(void *arg);
extern int func_ov016_021b277c(Ov016Rect *rect);
extern void func_ov016_021b3494(void *a0, int a1, int a2, Ov016Rect *a3, int a4, int a5);
extern void func_ov016_021b3460(void *a0, int a1, int a2, u16 a3, int A, int B, int C);
extern void func_ov016_021b298c(int x, int y, u16 tile, int palette, int width);
extern void func_ov016_021b5f20(int x, int y, int palette, int tile);
extern int Ov005_GetScrollThumbPosition(void *o);
extern char data_ov016_021bb164[];
extern Ov005CardListAnim gOv005_ScrollBar;
extern char data_ov016_021ba9e4[];
extern Ov016Rect data_ov016_021b9214, data_ov016_021b921e;
extern int data_ov016_021baad8[];
extern struct Mode data_02104e6c;
static inline int isActive(Ov016Rect *rect) {
    int on = 0;
    if (func_ov016_021b277c(rect)) on = data_ov016_021baad8[2] == 0 ? 1 : on;
    return on;
}
int func_ov016_021b61fc(Ov016List *p) {
    Ov005CardListAnim *state = &gOv005_ScrollBar;
    Ov016Rect *rect;
    int on;
    int y, textY;
    int i;
    func_ov016_021b7ed4(data_ov016_021bb164);
    rect = &data_ov016_021b9214;
    func_ov016_021b3494(data_ov016_021ba9e4, 14, isActive(rect), rect, -1, -1);
    rect = &data_ov016_021b921e;
    func_ov016_021b3494(data_ov016_021ba9e4, data_02104e6c.mode + 21, isActive(rect), rect, -1, -1);
    if (p->count > 6) {
        on = 0;
        if (state->zoneState == 2) on = 1;
        func_ov016_021b3460(data_ov016_021ba9e4, 2, on, 232, 8, 2, 1);
        on = 0;
        if (state->zoneState == 3) on = 1;
        func_ov016_021b3460(data_ov016_021ba9e4, 3, on, 232, 131, 2, 1);
        on = 0;
        if (state->zoneState == 1) on = 1;
        func_ov016_021b3460(data_ov016_021ba9e4, 4, on, 232, Ov005_GetScrollThumbPosition(state), 2, 1);
    }
    func_ov016_021b3460(data_ov016_021ba9e4, 0, -1, 132, p->cursor * 24 + 8, 2, 1);
    for (i = 0, y = 13, textY = 12; i < (p->count > 6 ? 6 : p->count); i++) {
        func_ov016_021b298c(21, y, (p->first + i) % 8 * 12 + 636, 5, 160);
        func_ov016_021b3460(data_ov016_021ba9e4, 7, 0, 211, y, 2, 0);
        func_ov016_021b5f20(211, textY, 2, (p->first + i) % 8 * 3 + 2);
        func_ov016_021b3460(data_ov016_021ba9e4, 6, 0, 185, y, 2, 0);
        func_ov016_021b5f20(185, textY, 2, (p->first + i) % 8 * 3 + 1);
        func_ov016_021b3460(data_ov016_021ba9e4, 5, 0, 159, y, 2, 0);
        func_ov016_021b5f20(159, textY, 2, (p->first + i) % 8 * 3);
        y += 24;
        textY += 24;
    }
    return 1;
}
