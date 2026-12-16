typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int kind, unk4, side, height, y, unk14, flags; } Window;
typedef struct { u32 attr; u16 tile; } Sprite;
typedef struct { u32 a; unsigned state:3; unsigned rest:29; } State;
extern State data_02104f4c;
extern int func_02005b38(int sel, int i);
typedef struct { int f0, f4; short next, f0a; } Node;
extern Node *func_02005dac(int which, int slot_i);
extern void func_02006110(int *out_a, int *out_b);
extern void *func_020061ac(void);
extern void func_0208b0f0(int unused0, int unused1, int unused2);
extern void func_020944a4(int unused0, int unused1, int unused2);
int func_ov004_021d9134(Window *w) {
    int touchX, touchY;
    Sprite sprite;
    int matrix[4];
    int top, x, i, side, inside, button, scaleOrTop, tile;
    u32 base;
    int y = w->y + ((192 - w->height) / 2 - 8);
    button = 56;
    if (w->kind == 2) {
        int mode = w->flags & 15;
        side = w->side;
        if ((unsigned)(mode - 2) <= 1) {
            if (mode == 3 && data_02104f4c.state > 1) scaleOrTop = 1; else scaleOrTop = 0;
            if (scaleOrTop) button = 76;
            x = 128 - button / 2;
            top = y + 5;
            func_02006110(&touchX, &touchY);
            inside = 0;
            if (touchX >= x && touchY >= top && touchX < x + button && touchY < top + 24) inside = 1;
            tile = 1024;
            if (func_020061ac() && inside) tile = 2048;
            sprite.attr = (((x - 4) & 511) << 16) | (((y - 2) & 255) | 0x4000 | 0xc0000000);
            sprite.tile = (tile / 128) | 0x400;
            if (scaleOrTop) {
                char *affine;
                func_0208b0f0((int)matrix, 0xbbb, 0x1000);
                affine = (char *)func_02005b38(2, 31);
                *(u16 *)(affine + 6) = matrix[0] >> 4;
                *(u16 *)(affine + 14) = matrix[1] >> 4;
                *(u16 *)(affine + 22) = matrix[2] >> 4;
                *(u16 *)(affine + 30) = matrix[3] >> 4;
                sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - 18) & 255) | 0x400000;
                sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | 0x3e000000;
            }
            func_020944a4((int)&sprite, (int)func_02005dac(2, 0), 6);
        } else if (mode == 4) {
            scaleOrTop = y + 5;
            func_02006110(&touchX, &touchY);
            base = ((y - 2) & 255) | 0xc0004000;
            i = 0;
            do {
                button = 0;
                if (side) {
                    if (touchX >= 160 && touchY >= scaleOrTop && touchX < 216 && touchY < scaleOrTop + 24) button = 1;
                    tile = 1024 - (i * 2048) / 2;
                    if (func_020061ac() && button) tile = 2048;
                    x = 156;
                } else {
                    if (touchX >= 48 && touchY >= scaleOrTop && touchX < 104 && touchY < scaleOrTop + 24) button = 1;
                    tile = 1024 - (i * 2048) / 2;
                    if (func_020061ac() && button) tile = 2048;
                    x = 44;
                }
                sprite.attr = base | (((x - 4) & 511) << 16);
                sprite.tile = (tile / 128) | 0x400;
                func_020944a4((int)&sprite, (int)func_02005dac(2, 0), 6);
                side = 1 - side;
                i++;
            } while (i < 2);
        }
    }
    return 1;
}
