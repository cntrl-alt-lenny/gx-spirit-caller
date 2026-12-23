typedef struct { int f0, f4; short next, f0a; } Node;
typedef struct { int state, f4, side, height, y, f14; unsigned flags; } State;
typedef struct { unsigned attr; unsigned short tile; } Sprite;
extern Node *func_02005d90(int which, int slot_i);
extern void func_020060f4(int *out_a, int *out_b);
extern void *func_02006190(void);
extern void func_020943b0(int unused0, int unused1, int unused2);
int func_ov005_021b1280(State *s)
{
    int y, inside, offset;
    offset = (192 - s->height) / 2 - 8;
    y = s->y + offset;
    inside = 0;
    int xTouch, yTouch;
    Sprite sprite;
    if (s->state == 1) {
        func_020060f4(&xTouch, &yTouch);
        switch (s->flags & 15) {
        case 1: {
            int top = s->y + offset + 5;
            int tile;
            if (xTouch >= top && yTouch >= top && xTouch < 152 && yTouch < top + 18)
                inside = 1;
            tile = 39;
            if (func_02006190() && inside) tile = 47;
            sprite.attr = ((y - 2) & 255) | 0xc0614000;
            sprite.tile = tile | 0x6400;
            func_020943b0((int)&sprite, (int)func_02005d90(2, 0), 6);
            break;
        }
        case 2: {
            int i = inside;
            int side;
            int top = s->y + offset + 5;
            int step = i;
            side = s->side;
            for (; i < 2; i++) {
                int hit = 0;
                int tile;
                int x;
                if (side) {
                    if (xTouch >= 160 && yTouch >= top && xTouch < 208 && yTouch < top + 18) hit = 1;
                    tile = 39 - step;
                    if (func_02006190() && hit) tile = 47;
                    x = 156;
                } else {
                    if (xTouch >= 48 && yTouch >= top && xTouch < 96 && yTouch < top + 18) hit = 1;
                    tile = 39 - step;
                    if (func_02006190() && hit) tile = 47;
                    x = 44;
                }
                sprite.attr = ((y - 2) & 255) | 0xc0004000 | (((x - 4) & 511) << 16);
                sprite.tile = tile | 0x6400;
                func_020943b0((int)&sprite, (int)func_02005d90(2, 0), 6);
                side = 1 - side;
                step += 8;
            }
            break;
        }
        }
    }
    return 1;
}
