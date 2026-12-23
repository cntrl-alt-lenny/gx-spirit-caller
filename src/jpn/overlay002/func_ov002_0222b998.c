typedef unsigned short u16;
struct Self { u16 id; u16 pad[3]; u16 values[4]; };
struct State { char pad[0x5a8]; int mode; int side; };
struct Context { char pad[0xcec]; int side; };
extern struct State data_ov002_022ce1a8;
extern struct Context data_ov002_022d008c;
extern u16 data_ov002_022d0e3c[];
extern int func_ov002_021b9a84(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
/* Original caller supplies no argument for the unused parameter. */
extern void func_ov002_021e2a4c();
/* Original caller supplies no argument for the unused parameter. */
extern void func_ov002_021e2b6c();
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226b0a4(int arg0, int arg1, int arg2);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222b998(u16 *self) {
    int side = data_ov002_022ce1a8.side;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        data_ov002_022ce1a8.side = data_ov002_022d008c.side;
        self[6] = func_ov002_021ca1d8(0);
        self[7] = func_ov002_021ca1d8(1);
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        if (((struct Self *)self)->values[side + 2] == 0) return 0x78;
        if (func_ov002_021bc538(side) < func_ov002_022535a4(side, self[0], 0))
            self[5] = func_ov002_021bc538(side);
        else
            self[5] = func_ov002_022535a4(side, self[0], 0);
        if (self[5] == 0) return 0x78;
        return 0x7e;
    case 0x7e:
        func_ov002_0226b0a4(side, self[0], self[5]);
        self[4] = 0;
        return 0x7d;
    case 0x7d:
        if (self[4] >= self[5]) return 0x78;
        func_ov002_0227acc8(side, (void *)func_ov002_021b9a84(data_ov002_022d0e3c[self[4] + 1]), 1, 0);
        self[4]++;
        return 0x7d;
    case 0x78:
        data_ov002_022ce1a8.side = 1 - side;
        if (data_ov002_022ce1a8.side != data_ov002_022d008c.side) return 0x7f;
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}


