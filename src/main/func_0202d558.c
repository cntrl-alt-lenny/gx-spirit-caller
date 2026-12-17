typedef unsigned short u16;
typedef struct { unsigned int a,b; char pad8[0x14]; unsigned int low8:8; unsigned int:24; char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { int active, id; char pad8[0x60]; int bg, fg; } State;
extern State data_0219ad48;
extern state_t data_02102c90;
extern int data_02102c7c;
extern int data_020bead0[];
extern char data_020c6d44[], data_020c6d50[], data_020c6d58[], data_020c6d64[];
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02001d84(void *p, int b, int c);
extern void func_02001e94(Dims02001e94 *p, u16 *dst, int val, int shift);
extern void func_02005088(void *a0, int a1, int a2, int a3, int a4, int a5);
extern int func_0201d4b4(int sel);
extern int func_0201d530(int sel);
extern void func_0202b360(int unused, int *out);
extern char *func_0202b830(int idx);
extern char *func_0202b854(int idx);
extern unsigned int func_0202b890(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_0202b950(int unused0);
extern int func_0202b980(int unused0);
extern void func_0202d2dc(int a);
extern void func_0202d3c4(int a0);
extern void func_0202d4a8(int a0, int a1);
extern int func_0202e234(int x);
extern void func_02094504(int value, void *dst, int size);
extern int func_020a978c(char *dst, const char *fmt, ...);

void func_0202d558(void) {
    char atkText[0x20];
    char defText[0x20];
    int bits[2];
    int base;
    int i;
    int count;
    u16 *tile;

    {
        int kind = func_0202b890(data_0219ad48.id);
        u16 *icon = (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x580);
        func_0202d3c4(kind);
        icon[0] = 0x2107;
        icon[1] = 0x2108;
        icon[0x20] = 0x2109;
        icon[0x21] = 0x210a;
    }
    base = func_0201d530(data_0219ad48.fg) + 0x1e60;
    func_02094504(0, (void *)base, 0x280);
    func_02001d0c(&data_02102c90, 10, 2);
    func_02005088(&data_02102c90, (int)func_0202b830(func_0202b890(data_0219ad48.id)), base, 2, 2, 12);
    func_02001e94((Dims02001e94 *)&data_02102c90, (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x584), 0xf3, 1);
    base = func_0201d530(data_0219ad48.fg) + 0x1a20;
    func_02094504(0, (void *)base, 0x440);
    if (func_0202e234(data_0219ad48.id) != 0) {
        int old;
        int def;
        int atk;
        u16 *map;
        old = data_02102c7c;
        atk = func_0202b950(data_0219ad48.id);
        def = func_0202b980(data_0219ad48.id);
        if (atk == 0xffff) __memcpy(atkText, data_020c6d44, 9);
        else func_020a978c(atkText, data_020c6d50, atk);
        if (def == 0xffff) __memcpy(defText, data_020c6d58, 9);
        else func_020a978c(defText, data_020c6d64, def);
        func_02001d0c(&data_02102c90, 0x11, 2);
        func_02001d84(&data_02102c90, 8, 0);
        data_02102c7c = 1;
        func_02005088(&data_02102c90, (int)atkText, base, 1, 2, 12);
        func_02005088(&data_02102c90, (int)defText, base, 0x47, 2, 12);
        data_02102c7c = old;
        map = (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x59c);
        func_02001e94((Dims02001e94 *)&data_02102c90, map, 0xd1, 1);
    } else {
        int kind = func_0202b8c0(data_0219ad48.id);
        u16 *icon = (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x59c);
        char *text;
        u16 *map;
        func_0202d2dc(kind);
        icon[0] = 0x310b;
        icon[1] = 0x310c;
        icon[0x20] = 0x310d;
        icon[0x21] = 0x310e;
        func_02001d0c(&data_02102c90, 0xf, 2);
        text = func_0202b854(kind);
        func_02005088(&data_02102c90, (int)text, base, 2, 2, 12);
        map = (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x5a0);
        func_02001e94((Dims02001e94 *)&data_02102c90, map, 0xd1, 1);
    }
    tile = (u16 *)(func_0201d4b4(data_0219ad48.fg) + 0x500);
    func_0202b360(data_0219ad48.id, bits);
    {
        u16 val;
        int t;
        count = 0;
        t = 0x10f;
        for (i = 0; i < 34; i++) {
            int idx = data_020bead0[i];
            if (((unsigned int)bits[idx / 32] >> (idx & 31)) & 1) {
                val = t | ((count + 6) << 12);
                func_0202d4a8(count, idx);
                tile[0] = val;
                tile[1] = val + 1;
                tile[0x20] = val + 2;
                tile[0x21] = val + 3;
                count++;
                tile += 2;
                t += 4;
                if (count >= 6) break;
            }
        }
    }
    for (; count < 6; count++) {
        tile[0] = tile[1] = 0;
        tile[0x20] = tile[0x21] = 0;
        tile += 2;
    }
}
