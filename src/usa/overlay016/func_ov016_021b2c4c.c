/* func_ov016_021b2c4c..func_ov016_021b3074: the two-button menu.
 *
 * One file because the button rectangles are defined here: mwcc 2.0 then
 * reads their fields through .data+0 and forms their address through the
 * symbol, which is where the two pool words for one address come from. */
#include <nitro/gx.h>

typedef unsigned short u16;
typedef struct { u16 x, y; unsigned char w, h; u16 w2, h2; } Rect;
typedef struct { int state, phase, timer, page; char pad[0x88]; u16 flags; } Menu;
typedef struct { unsigned char pad0[8]; int f_8; } state_021b5a28_t;

Rect data_ov016_021b8ea0[3] = {
    { 228, 165, 26, 26, 2, 0 },
    { 18, 59, 220, 21, 2, 2 },
    { 18, 107, 220, 21, 2, 2 },
};
extern u16 data_02104acc[];
extern char data_ov016_021b95e0[], data_ov016_021baa8c[], data_ov016_021baad8[], data_ov016_021bab04[];

extern void *func_02006190(void);
extern int func_02009478(void *p);
extern char *func_0202c06c(int id);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_ov016_021b277c(Rect *rect);
extern int func_ov016_021b27f4(Rect *rect);
extern void func_ov016_021b298c(int x, int y, int tile, int palette, int width);
extern int func_ov016_021b31f0(void *arg0, int arg1);
extern void func_ov016_021b3398(void *arg0, int arg1, int arg2, Rect *arg3);
extern int func_ov016_021b34dc(void *arg0);
extern int func_ov016_021b3550(void *arg0);
extern void func_ov016_021b38e4(void *arg0);
extern int func_ov016_021b40b0(void *arg0);
extern int func_ov016_021b40e8(void *p);
extern int func_ov016_021b4674(void *arg0);
extern int func_ov016_021b53f0(void *p, int mode, char *text);
extern int func_ov016_021b58d4(state_021b5a28_t *p);
extern int func_ov016_021b5918(void *p);
extern int func_ov016_021b5c7c(void *p);
/* This caller passes a state pointer; the current callee C definition takes void. */
extern int func_ov016_021b61d0(void *arg0);
extern int func_ov016_021b61fc(void *p);
extern int func_ov016_021b6534(void *arg0);
extern void func_ov016_021b6ea0(void *p);
int func_ov016_021b3074(Menu *p);

int func_ov016_021b2c4c(Menu *p) {
    int blocked = 0;
    int palette;
    Rect cell;
    if (*(int *)(data_ov016_021baad8+8) != 0) {
        func_ov016_021b5c7c(data_ov016_021baad8);
        blocked = 1;
    }
    switch (p->phase) {
    case 0:
        { Rect *rect = data_ov016_021b8ea0;
        palette = 3;
        if (func_ov016_021b277c(rect) != 0) {
            if (blocked == 0) palette = 4;
        }
        func_ov016_021b3398(p,0,palette,rect);
        }
        { Rect *rect = &data_ov016_021b8ea0[1]; int active;
        active = 0;
        palette = 1;
        if (func_ov016_021b277c(rect) != 0 && blocked == 0) {
            p->page = 0;
            active = 1;
            func_ov016_021b38e4(p);
            palette = 2;
        }
        func_ov016_021b3398(p,0,active,rect);
        func_ov016_021b298c(0,data_ov016_021b8ea0[1].y+3,0x288,palette,0x100);
        }
        { Rect *rect = &data_ov016_021b8ea0[2]; int active;
        active = 0;
        palette = 1;
        if (func_ov016_021b277c(rect) != 0 && blocked == 0) {
            active = 1;
            p->page = active;
            func_ov016_021b38e4(p);
            palette = 2;
        }
        func_ov016_021b3398(p,0,active,rect);
        func_ov016_021b298c(0,data_ov016_021b8ea0[2].y+3,0x298,palette,0x100);
        }
        if (func_02006190() == 0 && blocked == 0) {
            Rect *rect = &data_ov016_021b8ea0[p->page+1];
            cell.x = rect->x-3;
            cell.y = rect->y-3;
            cell.h2 = rect->h2;
            cell.w2 = rect->w2;
            func_ov016_021b3398(p,0,2,&cell);
        }
        func_ov016_021b298c(0x20,0xa,0x27c,3,0xc0);
        break;
    case 1: func_ov016_021b40e8(data_ov016_021baa8c); break;
    case 2: func_ov016_021b61fc(data_ov016_021bab04); break;
    }
    return 1;
}

int func_ov016_021b2e6c(Menu *p) {
    char *base = data_ov016_021b95e0;
    int done = 0;
    if (*(int *)(data_ov016_021baad8 + 8) != 0) {
        if (func_ov016_021b5918(data_ov016_021baad8)) {
            func_ov016_021b58d4((state_021b5a28_t *)data_ov016_021baad8);
            if ((p->flags & 2) && 1 - *(int *)(data_ov016_021baad8 + 0x10)) {
                func_ov016_021b6ea0(data_ov016_021bab04);
            }
            p->flags = 0;
        }
        if (*(int *)data_ov016_021baad8 == 0 && *(int *)(base + 0x13f4) != 0) {
            p->timer += (p->timer < 0x40);
            if (p->timer == 8) func_02009478(base + 0x44);
            if (p->timer >= 0x30) {
                if (p->timer == 0x30) func_020371b8(0x42, -1, 0, 1);
                GXx_SetMasterBrightness_((unsigned short *)0x0400006c, 0x30 - p->timer);
                GXx_SetMasterBrightness_((unsigned short *)0x0400106c, 0x30 - p->timer);
            }
            if (p->timer >= 0x40) done = 1;
        }
    } else {
        switch (p->state) {
        case 0:
            p->timer++;
            GXx_SetMasterBrightness_((unsigned short *)0x0400006c, p->timer - 0x10);
            GXx_SetMasterBrightness_((unsigned short *)0x0400106c, p->timer - 0x10);
            if (p->timer >= 0x10) {
                p->state = 1;
                p->timer = 0;
            }
            break;
        case 1:
            if (func_ov016_021b3074(p)) {
                if (*(int *)(base + 0x13f4) == 0) p->state = 2;
                else func_ov016_021b53f0(data_ov016_021baad8, 0, func_0202c06c(0x6b3));
                p->timer = 0;
            }
            break;
        case 2:
            p->timer++;
            GXx_SetMasterBrightness_((unsigned short *)0x0400006c, -p->timer);
            GXx_SetMasterBrightness_((unsigned short *)0x0400106c, -p->timer);
            if (p->timer >= 0x10) done = 1;
            break;
        }
    }
    return done;
}

int func_ov016_021b3074(Menu *p) {
    switch (p->phase) {
    case 0:
        if (data_02104acc[41] != 0) {
            if (data_02104acc[42] & 0xc0) {
                p->page = 1 - p->page;
                func_ov016_021b38e4(p);
                func_020371b8(0x38, -1, 0, 1);
            } else if (data_02104acc[42] & 1) {
                return func_ov016_021b31f0(p, p->page + 1);
            } else if (data_02104acc[42] & 2) {
                return func_ov016_021b31f0(p, 0);
            }
        } else {
            if (func_ov016_021b27f4(&data_ov016_021b8ea0[0]))
                return func_ov016_021b31f0(p, 0);
            if (func_ov016_021b27f4(&data_ov016_021b8ea0[1]))
                return func_ov016_021b31f0(p, 1);
            if (func_ov016_021b27f4(&data_ov016_021b8ea0[2]))
                return func_ov016_021b31f0(p, 2);
        }
        break;
    case 1:
        if (func_ov016_021b4674(data_ov016_021baa8c)) {
            func_ov016_021b40b0(data_ov016_021baa8c);
            func_ov016_021b34dc(p);
            func_ov016_021b3550(p);
            p->phase = 0;
        }
        break;
    case 2:
        if (func_ov016_021b6534(data_ov016_021bab04)) {
            func_ov016_021b61d0(data_ov016_021bab04);
            p->phase = 0;
            func_ov016_021b34dc(p);
            func_ov016_021b3550(p);
        }
        break;
    }
    return 0;
}
