typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int f0, f4; short next, f0a; } Node;
typedef struct { u16 x, y, w, h, priority, slot; } Button;
typedef struct { u32 attr; u16 tile; } Sprite;
struct Colors { u16 v[5]; };
struct Mode { u32 pad; u32 mode:3; u32 other:29; char pad8[0xa58]; int num; };
extern Node *func_02005d90(int which, int slot_i);
extern void *func_02006190(void);
extern Node *func_0201e910(int which, void *src, void *offset, int index, int mode, void *matrix, int slot, int priority, int tile, int palette, int objmode, int mosaic);
extern int func_0202cda4(void);
extern void func_020943b0(const void *src, void *dst, int size);
extern int func_ov009_021ac378(int dummy, u16 *rect);
extern int func_ov009_021ace3c(void *param0);
extern void func_ov009_021ad134(int unused, u16 *dst, const u16 *src, int count, int palette);
extern struct Mode data_02104e6c;
extern struct Colors data_ov009_021ad76c;
extern Button data_ov009_021ad938[];
extern Button data_ov009_021ad9c8, data_ov009_021ad9d4, data_ov009_021ad9e0;
extern Button data_ov009_021ad9ec, data_ov009_021ad9f8, data_ov009_021ada04;

static inline void drawCell(int *o, int cell, int *pos, int slot, int priority) {
    func_0201e910(2, *(char **)(o[3] + 0x2c) + cell * 8, pos, 0, 0, 0, slot, priority, 0x2200, 0, 0, 0);
}

int func_ov009_021ab918(int *o) {
    int pos[2];
    Sprite sprite;
    struct Colors colors = data_ov009_021ad76c;
    Button *r;
    u16 *rect;
    int index, i, hit, mode, x, num;
    int px, py;

    if (o[10] == 0 && func_02006190() == 0) {
        if (o[15] != 0) {
            o[15] = 0;
            if ((func_ov009_021ace3c(o) & 15) != 14) {
                index = func_ov009_021ace3c(o) & 15;
                r = data_ov009_021ad938;
            } else {
                index = o[14] + 16;
                r = data_ov009_021ad938;
            }
            r += index;
            o[15] = 1;
        } else {
            if ((func_ov009_021ace3c(o) & 15) != 14)
                r = &data_ov009_021ad938[func_ov009_021ace3c(o) & 15];
            else
                r = &data_ov009_021ad938[o[14] + 16];
        }
        px = r->x;
        py = r->y;
        pos[0] = px - 4;
        pos[1] = py - 4;
        if (o[13] > 0) {
            sprite.attr = (((px - 4) & 511) << 16) | (((py - 4) & 255) | 0xc0000000);
            sprite.tile = 0x100c;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
        } else if (o[14] <= 1) {
            sprite.attr = (((px - 4) & 511) << 16) | (((py - 4) & 255) | 0xc0004000);
            sprite.tile = 0x101c;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
            sprite.attr = ((pos[0] & 511) << 16) | ((pos[1] + 30) & 255);
            sprite.tile = 0x101e;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
            sprite.attr = (((pos[0] + 32) & 511) << 16) | (((pos[1] + 30) & 255) | 0x40004000);
            sprite.tile = 0x101f;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
            sprite.attr = ((pos[0] & 511) << 16) | (((pos[1] + 38) & 255) | 0xc0004000);
            sprite.attr |= 0x20000000;
            sprite.tile = 0x101c;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
        } else {
            sprite.attr = (((px - 4) & 511) << 16) | (((py - 4) & 255) | 0xc0000000);
            sprite.tile = 0x101c;
            func_020943b0(&sprite, func_02005d90(2, 0), 6);
        }
        func_ov009_021ad134((int)o, (u16 *)0x05000636, colors.v, 5, 0x00600100);
    }
    for (i = 0; i < 12; i++) {
        r = &data_ov009_021ad938[i];
        pos[0] = (r->x + 1) << 12;
        pos[1] = (r->y + 1) << 12;
        hit = o[10] != 0 ? 0 : func_ov009_021ac378((int)o, (u16 *)r);
        drawCell(o, hit + i * 2, pos, r->slot, r->priority);
    }
    r = &data_ov009_021ad9c8;
    mode = data_02104e6c.mode;
    pos[0] = (r->x + 1) << 12;
    pos[1] = (r->y + 1) << 12;
    hit = o[10] != 0 ? 0 : func_ov009_021ac378((int)o, (u16 *)r);
    if (mode == 0)
        drawCell(o, hit + 24, pos, r->slot, r->priority);
    else
        drawCell(o, hit + 28, pos, r->slot, r->priority);
    r = &data_ov009_021ad9d4;
    pos[0] = (r->x + 1) << 12;
    pos[1] = (r->y + 1) << 12;
    hit = o[10] != 0 ? 0 : func_ov009_021ac378((int)o, (u16 *)r);
    if (mode == 0)
        drawCell(o, hit + 26, pos, r->slot, r->priority);
    else
        drawCell(o, hit + (mode + 14) * 2, pos, r->slot, r->priority);
    r = &data_ov009_021ad9e0;
    pos[0] = r->x << 12;
    pos[1] = r->y << 12;
    hit = o[10] != 0 ? 0 : func_ov009_021ac378((int)o, (u16 *)r);
    drawCell(o, hit + 42, pos, r->slot, r->priority);
    rect = (u16 *)&data_ov009_021ad9f8;
    pos[0] = rect[0] << 12;
    pos[1] = rect[1] << 12;
    drawCell(o, 44, pos, rect[5], rect[4]);
    rect = (u16 *)&data_ov009_021ada04;
    pos[0] = rect[0] << 12;
    pos[1] = rect[1] << 12;
    drawCell(o, 45, pos, rect[5], rect[4]);
    x = 228;
    sprite.attr = ((x & 511) << 16) | 0x40000002;
    sprite.tile = 0x80a;
    func_020943b0(&sprite, func_02005d90(2, 0), 6);
    num = data_02104e6c.num;
    x -= 14;
    do {
        sprite.attr = ((x & 511) << 16) | 0x40000002;
        sprite.tile = (num % 10) | 0x800;
        func_020943b0(&sprite, func_02005d90(2, 0), 6);
        num /= 10;
        x -= 11;
    } while (num > 0);
    if (func_0202cda4() != 0) {
        r = &data_ov009_021ad9ec;
        pos[0] = r->x << 12;
        pos[1] = r->y << 12;
        hit = o[10] != 2 ? 0 : func_ov009_021ac378((int)o, (u16 *)r);
        drawCell(o, hit + 40, pos, r->slot, r->priority);
    }
    return 1;
}
