/* func_ov008_021ad984..func_ov008_021ae5e8: the card list page.
 *
 * One file because the page state is defined here, with an initialiser: mwcc
 * 2.0 then reads its fields through .bss+0 and forms its address through the
 * symbol, which is where the two pool words for one address come from. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[4]; u16 page:8, cursor:8; u16 count:8, selected:8; u16 delta; char pada[2]; u32 bits[2]; int flags; u32 total; } State;
typedef struct { char pad[4]; u16 f4:8, f5:8; u16 index:8, other:8; } Selection;
typedef struct { char pad[0x55c]; int cancel, confirm; char pad2[0xd0]; int flags, changed; } Context;
typedef struct { u16 count; char pad[50]; } Entry;
typedef struct { int value; char pad[0x30]; } EntryBits;
typedef struct { char pad[0x58]; u16 repeat; } Input;
typedef struct { char pad[0xa60]; u32 limit; } Global;
typedef struct { char pad[0x54]; u16 pressed, repeat; } Keys;
typedef struct { int f0; int f4; short next; short f0a; } Node;

State data_ov008_021b2ca8 = {0};
extern Selection data_ov008_021b2ca0;
extern Context data_ov008_021b2660;
extern Entry data_ov008_021b267c[];
extern EntryBits data_ov008_021b2680[], data_ov008_021b2684[];
extern Input data_ov008_021b2b60;
extern Global data_02104e6c;
extern Keys data_02104acc;

extern Node *func_02005d90(int which, int slot_i);
extern void func_020060f4(int *, int *);
extern u32 func_02006148(void);
extern u32 func_02006160(void);
extern u32 func_02006178(void);
extern int func_020371b8(int, int, int, int);
extern void MIi_CpuCopy16(int unused0, int unused1, int unused2);
extern void MIi_CpuClearFast(int value, void *dest, int size);
extern int func_ov008_021aa498(int, int, int, int);
extern void func_ov008_021ab3a4(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
extern void func_ov008_021ab95c(int, int);
extern void func_ov008_021abbfc(void);
extern void func_ov008_021abf8c(int x, int *out, int a2);
extern void func_ov008_021abfd8(int a0, int a1, int a2);
extern void func_ov008_021ac128(void);
extern void func_ov008_021ad96c(void);
extern int func_ov008_021b1dbc(void);

void func_ov008_021ad984(int keep)
{
    u32 total = data_ov008_021b2ca8.total;
    int index;
    u16 count;

    MIi_CpuClearFast(0, &data_ov008_021b2ca8, sizeof(State));
    if (keep != 0) return;
    index = data_ov008_021b2ca0.index;
    count = data_ov008_021b267c[index].count;
    data_ov008_021b2ca8.count = count / 5;
    if (count % 5 != 0) data_ov008_021b2ca8.count++;
    data_ov008_021b2ca8.selected = count;
    data_ov008_021b2ca8.bits[0] = data_ov008_021b2680[index].value;
    data_ov008_021b2ca8.bits[1] = data_ov008_021b2684[index].value;
    data_ov008_021b2ca8.total = total;
}

void func_ov008_021ada98(int x) { int v = data_ov008_021b2ca8.page; func_ov008_021abf8c(x, &v, data_ov008_021b2ca8.count - 2);if (v != data_ov008_021b2ca8.page) { if (data_ov008_021b2ca8.page < v) data_ov008_021b2ca8.delta = 4; else data_ov008_021b2ca8.delta = -4;data_ov008_021b2ca8.page = v; } }

void func_ov008_021adb20(void) {
    int x, y, i, rows, spacing, n, old, left, top; unsigned short index;
    func_020060f4(&x, &y);
    if (func_ov008_021aa498(2, 0xa4, 0x2c, 0xbe)) {
        if (func_02006148()) data_ov008_021b2660.confirm = 1;
        data_ov008_021b2660.flags |= 2;
    } else data_ov008_021b2660.confirm = 0;
    if (func_ov008_021aa498(0xe3, 0xa4, 0xfd, 0xbe)) {
        if (func_02006148()) data_ov008_021b2660.cancel = 1;
        data_ov008_021b2660.flags |= 1;
    } else data_ov008_021b2660.cancel = 0;
    if (data_ov008_021b2ca8.count > 2) {
        if (func_ov008_021aa498(0xdc, 0x19, 0xf4, 0x2e)) {
            data_ov008_021b2660.flags |= 0x40;
            data_ov008_021b2ca8.flags = data_ov008_021b2660.flags;
            if (data_ov008_021b2b60.repeat == 0) {
                if (data_ov008_021b2ca8.page != 0) {
                    data_ov008_021b2ca8.page = (unsigned short)(data_ov008_021b2ca8.page + 0xffff);
                    data_ov008_021b2ca8.delta = 0xfffc;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (func_ov008_021aa498(0xc, 0xc, 0xd4, 0x14)) {
            if (data_ov008_021b2b60.repeat == 0) {
                if (data_ov008_021b2ca8.page != 0) {
                    data_ov008_021b2ca8.page = (unsigned short)(data_ov008_021b2ca8.page + 0xffff);
                    data_ov008_021b2ca8.delta = 0xfffc;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (func_ov008_021aa498(0xdc, 0x85, 0xf4, 0x9a)) {
            data_ov008_021b2660.flags |= 0x80;
            data_ov008_021b2ca8.flags = data_ov008_021b2660.flags;
            if (data_ov008_021b2b60.repeat == 0) {
                if (data_ov008_021b2ca8.count - 2 > data_ov008_021b2ca8.page) {
                    data_ov008_021b2ca8.page = (unsigned short)(data_ov008_021b2ca8.page + 1);
                    data_ov008_021b2ca8.delta = 4;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (func_ov008_021aa498(0xc, 0x9c, 0xd4, 0xa4)) {
            if (data_ov008_021b2b60.repeat == 0) {
                if (data_ov008_021b2ca8.count - 2 > data_ov008_021b2ca8.page) {
                    data_ov008_021b2ca8.page = (unsigned short)(data_ov008_021b2ca8.page + 1);
                    data_ov008_021b2ca8.delta = 4;
                    data_ov008_021b2b60.repeat = 8;
                }
            } else data_ov008_021b2b60.repeat--;
        }
        if (func_ov008_021aa498(0xdc, 0x2e, 0xf4, 0x85)) {
            func_ov008_021ada98(y);
            data_ov008_021b2660.flags |= 0x100;
            data_ov008_021b2ca8.flags = data_ov008_021b2660.flags;
        }
    }
    n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
    rows = n > 5 ? 0x16 : 0x38;
    n -= data_ov008_021b2ca8.page * 5;
    if (n > 10) n = 10;
    if (data_ov008_021b267c[data_ov008_021b2ca0.index].count > 10)
        spacing = 0xc8 / ((n > 5 ? 5 : n) * 2);
    else spacing = 0xe8 / ((n > 5 ? 5 : n) * 2);
    for (i = 0; i < n; i++) {
        left = spacing * (i % 5 * 2 + 1) - 4; top = rows + i / 5 * 0x46;
        if (func_ov008_021aa498(left, top, left + 0x20, top + 0x40)) {
            old = data_ov008_021b2ca8.cursor;
            data_ov008_021b2ca8.cursor = (unsigned short)i;
            if (func_02006148()) {
                data_ov008_021b2ca8.selected = (unsigned short)(data_ov008_021b2ca8.page * 5 + data_ov008_021b2ca8.cursor);
                index = data_ov008_021b2ca8.selected;
                if (data_ov008_021b2ca8.bits[index / 32] & (1 << (index % 32))) {
                    data_ov008_021b2ca8.bits[index / 32] &= ~(1 << (index % 32));
                    func_ov008_021ad96c();
                    func_020371b8(0x43, -1, 0, 1);
                } else {
                    data_ov008_021b2ca8.bits[index / 32] |= 1 << (index % 32);
                    func_ov008_021ad96c();
                    if (data_ov008_021b2660.changed == 0) data_ov008_021b2660.changed++;
                    func_020371b8(0x3a, -1, 0, 1);
                }
            } else if (old != data_ov008_021b2ca8.cursor) func_020371b8(0x38, -1, 0, 1);
            break;
        }
    }
    if (func_ov008_021aa498(0x2e, 0xa4, 0x48, 0xbe)) {
        data_ov008_021b2660.flags |= 4;
        if (func_02006148()) {
            n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
            for (i = 0; i < n; i++) data_ov008_021b2ca8.bits[i / 32] |= 1 << (i % 32);
            func_ov008_021ad96c();
            if (data_ov008_021b2660.changed == 0) data_ov008_021b2660.changed++;
            func_020371b8(0x3a, -1, 0, 1);
        }
    }
    if (func_ov008_021aa498(0x4a, 0xa4, 0x64, 0xbe)) {
        data_ov008_021b2660.flags |= 8;
        if (func_02006148()) {
            n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
            for (i = 0; i < n; i++) data_ov008_021b2ca8.bits[i / 32] &= ~(1 << (i % 32));
            func_ov008_021ad96c();
            func_020371b8(0x43, -1, 0, 1);
        }
    }
    if (func_ov008_021b1dbc() && func_ov008_021aa498(0xe3, 0, 0x100, 0x14)) data_ov008_021b2660.flags |= 0x400;
}

void func_ov008_021ae27c(int a) {
    int n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
    int i, count = n, offset = 0, tile, x, y, index, spacing, ybase, page;
    page = data_ov008_021b2ca8.page;
    ybase = n > 5 ? 23 : 56;
    tile = data_ov008_021b2ca0.f4 % 8 + data_ov008_021b2ca0.f5;
    struct { unsigned int attr; unsigned short tile; unsigned short pad; } obj;
    if (a != 0) {
        if (a > 0) { offset = (4-a)*18; page--; }
        else offset = a * -18;
        index = page * 5;
        count -= index;
        if (count > 15) count = 15;
        if (data_ov008_021b2ca8.cursor > count - 6) data_ov008_021b2ca8.cursor = (unsigned short)(count-6);
    } else {
        index = page * 5;
        count -= index;
        if (count > 10) count = 10;
        if (data_ov008_021b2ca8.cursor > count - 1) data_ov008_021b2ca8.cursor = (unsigned short)(count-1);
    }
    if ((unsigned int)n > 10) spacing = 200 / ((count > 5 ? 5 : count)*2);
    else spacing = 232 / ((count > 5 ? 5 : count)*2);
    if (tile > 7) tile -= 8;
    for (i=0; i<count; i++) {
        obj.tile = (unsigned short)((tile*16 + 659) | 0xc00);
        x = spacing * ((i%5)*2+1)-4;
        y = (i/5)*70+ybase;
        obj.attr = ((y-offset)&255) | 0xc000a000 | ((x & 0x1ff) << 16);
        MIi_CpuCopy16((int)&obj, (int)func_02005d90(2,0), 8);
        if (i == data_ov008_021b2ca8.cursor && a == 0) func_ov008_021ab95c(x-2,y-2);
        if (data_ov008_021b2ca8.bits[index/32] & (1 << (index%32))) func_ov008_021ab3a4(x+4,y+16-offset,0,0,28,2,1024,3);
        index++;
    }
}

void func_ov008_021ae550(void) {
    func_ov008_021ae27c((signed char)data_ov008_021b2ca8.delta);
    if (data_ov008_021b2ca8.delta != 0) {
        data_ov008_021b2660.flags = data_ov008_021b2ca8.flags;
        if ((signed char)data_ov008_021b2ca8.delta > 0)
            data_ov008_021b2ca8.delta--;
        else if ((signed char)data_ov008_021b2ca8.delta < 0)
            data_ov008_021b2ca8.delta++;
    }
    if (data_ov008_021b2ca8.count > 2)
        func_ov008_021abfd8(data_ov008_021b2ca8.page, data_ov008_021b2ca8.count - 2, 1);
    func_ov008_021abbfc();
}

int func_ov008_021ae5e8(void) {
    if (data_ov008_021b2ca8.delta == 0) {
        if (func_02006160()) {
            if (data_ov008_021b2660.cancel) {
                data_ov008_021b2680[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[0];
                data_ov008_021b2684[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[1];
                func_020371b8(0x42,-1,0,1); return 4;
            } else if (data_ov008_021b2660.confirm) {
                if (data_ov008_021b2ca8.total > data_02104e6c.limit) { func_020371b8(0x43,-1,0,1); return 6; } else if ((int)data_ov008_021b2ca8.total > 0 && data_ov008_021b2ca8.total <= data_02104e6c.limit) {
                    data_ov008_021b2680[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[0];
                    data_ov008_021b2684[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[1];
                    func_020371b8(0x3a,-1,0,1); return 5;
                }
            }
        } else if (func_02006178()) { func_ov008_021adb20(); }
        else {
            data_ov008_021b2ca8.flags = 0;

            if (data_02104acc.pressed & 1) {
                int i = data_ov008_021b2ca8.page * 5 + data_ov008_021b2ca8.cursor;
                if (data_ov008_021b2ca8.bits[i / 32] & (1u << (i % 32))) {
                    data_ov008_021b2ca8.bits[i / 32] &= ~(1u << (i % 32));
                    func_ov008_021ad96c(); func_020371b8(0x43,-1,0,1);
                } else {
                    data_ov008_021b2ca8.bits[i / 32] |= 1u << (i % 32);
                    func_ov008_021ad96c();
                    if (!data_ov008_021b2660.changed) data_ov008_021b2660.changed++;
                    func_020371b8(0x3a,-1,0,1);
                }
            } else if (data_02104acc.repeat & 0x20) {
                if (data_ov008_021b2ca8.cursor < 5) {
                    if (data_ov008_021b2ca8.cursor == 0) data_ov008_021b2ca8.cursor = 4;
                    else data_ov008_021b2ca8.cursor--;
                    func_020371b8(0x38,-1,0,1);
                } else {
                    if (data_ov008_021b2ca8.cursor == 5) data_ov008_021b2ca8.cursor = 9;
                    else data_ov008_021b2ca8.cursor--;
                    func_020371b8(0x38,-1,0,1);
                }
            } else if (data_02104acc.repeat & 0x10) {
                if (data_ov008_021b2ca8.cursor < 5) { data_ov008_021b2ca8.cursor = (data_ov008_021b2ca8.cursor + 1) % 5; func_020371b8(0x38,-1,0,1); }
                else { data_ov008_021b2ca8.cursor = (data_ov008_021b2ca8.cursor + 1) % 5 + 5; func_020371b8(0x38,-1,0,1); }
            } else if (data_02104acc.repeat & 0x40) {
                if (data_ov008_021b2ca8.cursor >= 5) { data_ov008_021b2ca8.cursor -= 5; func_020371b8(0x38,-1,0,1); }
                else if (data_ov008_021b2ca8.page) { data_ov008_021b2ca8.page--; func_020371b8(0x38,-1,0,1); data_ov008_021b2ca8.delta = 0xfffc; }
            } else if (data_02104acc.repeat & 0x80) {
                if (data_ov008_021b2ca8.cursor < 5) { data_ov008_021b2ca8.cursor += 5; func_020371b8(0x38,-1,0,1); }
                else if (data_ov008_021b2ca8.count - 2 > data_ov008_021b2ca8.page) { data_ov008_021b2ca8.page++; data_ov008_021b2ca8.delta = 4; func_020371b8(0x38,-1,0,1); }
            } else if (data_02104acc.pressed & 2) {
                data_ov008_021b2680[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[0];
                data_ov008_021b2684[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[1];
                func_020371b8(0x42,-1,0,1); return 4;
            } else if (data_02104acc.pressed & 0x200) {
                int i;
                int n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
                for (i = 0; i < n; i++) data_ov008_021b2ca8.bits[i / 32] |= 1u << (i%32);
                func_ov008_021ad96c();
                if (!data_ov008_021b2660.changed) data_ov008_021b2660.changed++;
                func_020371b8(0x3a,-1,0,1);
            } else if (data_02104acc.pressed & 0x100) {
                int i;
                int n = data_ov008_021b267c[data_ov008_021b2ca0.index].count;
                for (i = 0; i < n; i++) data_ov008_021b2ca8.bits[i / 32] &= ~(1u << (i%32));
                func_ov008_021ad96c(); func_020371b8(0x43,-1,0,1);
            } else if (data_02104acc.pressed & 0x400) {
                if (data_ov008_021b2ca8.total > data_02104e6c.limit) { func_020371b8(0x43,-1,0,1); return 6; } else if ((int)data_ov008_021b2ca8.total > 0 && data_ov008_021b2ca8.total <= data_02104e6c.limit) {
                    data_ov008_021b2680[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[0];
                    data_ov008_021b2684[data_ov008_021b2ca0.index].value = data_ov008_021b2ca8.bits[1];
                    func_020371b8(0x3a,-1,0,1); return 5;
                }
            }
        }
    }
    func_ov008_021ac128(); return 0;
}
