typedef unsigned short u16;
typedef struct { unsigned int a,b; char pad8[0x14]; unsigned int low8:8; unsigned int:24; char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { int active, id; char pad8[0x60]; int bg, fg; } State;
extern State data_0219ac68;
extern state_t data_02102bb0;
extern int data_02102b9c;
extern int data_020be9dc[];
extern char data_020c6c64[], data_020c6c70[], data_020c6c78[], data_020c6c84[];
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001d64(void *p, int b, int c);
extern void func_02001e74(Dims02001e94 *p, u16 *dst, int val, int shift);
extern void func_0200506c(void *a0, char *a1, int a2, int a3, int a4, int a5);
extern int func_0201d460(int sel);
extern int func_0201d4dc(int sel);
extern void func_0202b30c(int unused, int *out);
extern char *func_0202b7dc(int idx);
extern char *func_0202b800(int idx);
extern unsigned int func_0202b83c(int id);
extern unsigned int func_0202b86c(int id);
extern int func_0202b8fc(int unused0);
extern int func_0202b92c(int unused0);
extern void func_0202d288(int a);
extern void func_0202d370(int a0);
extern void func_0202d454(int a0, int a1);
extern int func_0202e1e0(int x);
extern void func_02094410(int value, void *dst, int size);
extern int func_020a9698(char *dst, const char *fmt, ...);

void func_0202d504(void) {
    char atkText[0x20];
    char defText[0x20];
    int bits[2];
    int base;
    int i;
    int count;
    u16 *tile;

    {
        int kind = func_0202b83c(data_0219ac68.id);
        u16 *icon = (u16 *)(func_0201d460(data_0219ac68.fg) + 0x580);
        func_0202d370(kind);
        icon[0] = 0x2107;
        icon[1] = 0x2108;
        icon[0x20] = 0x2109;
        icon[0x21] = 0x210a;
    }
    base = func_0201d4dc(data_0219ac68.fg) + 0x1e60;
    func_02094410(0, (void *)base, 0x280);
    func_02001cec(&data_02102bb0, 10, 2);
    func_0200506c(&data_02102bb0, func_0202b7dc(func_0202b83c(data_0219ac68.id)), base, 2, 2, 12);
    func_02001e74((Dims02001e94 *)&data_02102bb0, (u16 *)(func_0201d460(data_0219ac68.fg) + 0x584), 0xf3, 1);
    base = func_0201d4dc(data_0219ac68.fg) + 0x1a20;
    func_02094410(0, (void *)base, 0x440);
    if (func_0202e1e0(data_0219ac68.id) != 0) {
        int old;
        int def;
        int atk;
        u16 *map;
        old = data_02102b9c;
        atk = func_0202b8fc(data_0219ac68.id);
        def = func_0202b92c(data_0219ac68.id);
        if (atk == 0xffff) __memcpy(atkText, data_020c6c64, 9);
        else func_020a9698(atkText, data_020c6c70, atk);
        if (def == 0xffff) __memcpy(defText, data_020c6c78, 9);
        else func_020a9698(defText, data_020c6c84, def);
        func_02001cec(&data_02102bb0, 0x11, 2);
        func_02001d64(&data_02102bb0, 8, 0);
        data_02102b9c = 1;
        func_0200506c(&data_02102bb0, atkText, base, 1, 2, 12);
        func_0200506c(&data_02102bb0, defText, base, 0x47, 2, 12);
        data_02102b9c = old;
        map = (u16 *)(func_0201d460(data_0219ac68.fg) + 0x59c);
        func_02001e74((Dims02001e94 *)&data_02102bb0, map, 0xd1, 1);
    } else {
        int kind = func_0202b86c(data_0219ac68.id);
        u16 *icon = (u16 *)(func_0201d460(data_0219ac68.fg) + 0x59c);
        char *text;
        u16 *map;
        func_0202d288(kind);
        icon[0] = 0x310b;
        icon[1] = 0x310c;
        icon[0x20] = 0x310d;
        icon[0x21] = 0x310e;
        func_02001cec(&data_02102bb0, 0xf, 2);
        text = func_0202b800(kind);
        func_0200506c(&data_02102bb0, text, base, 2, 2, 12);
        map = (u16 *)(func_0201d460(data_0219ac68.fg) + 0x5a0);
        func_02001e74((Dims02001e94 *)&data_02102bb0, map, 0xd1, 1);
    }
    tile = (u16 *)(func_0201d460(data_0219ac68.fg) + 0x500);
    func_0202b30c(data_0219ac68.id, bits);
    {
        u16 val;
        int t;
        count = 0;
        t = 0x10f;
        for (i = 0; i < 34; i++) {
            int idx = data_020be9dc[i];
            if (((unsigned int)bits[idx / 32] >> (idx & 31)) & 1) {
                val = t | ((count + 6) << 12);
                func_0202d454(count, idx);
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
