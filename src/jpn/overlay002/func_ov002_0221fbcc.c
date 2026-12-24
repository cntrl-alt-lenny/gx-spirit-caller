typedef unsigned short u16;
struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 13;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 5;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
};
struct Self022101c4Arg;
struct State { char pad[0x5a8]; int mode; };
struct Scratch { char pad[0xd44]; int ready; char pad2[0x28]; int a, b, c; };
extern struct State data_ov002_022ce1a8;
extern struct Scratch data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern int func_ov002_022100d4(int arg0, struct Self022101c4Arg *self);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021ebe50(struct Card *, int, int);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_022592c0(int a, int b, int c);
extern int func_ov002_0225930c(void);
extern void func_ov002_021e2a4c(int unused0);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_021df728(struct Card *card, int side, int amount);
extern void func_ov002_021e2b6c();
int func_ov002_0221fbcc(struct Card *self, struct Self022101c4Arg *arg, int unused, int d) {
    int c, b, a;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        func_ov002_022100d4((int)self, arg);
        return 0x7f;
    case 0x7f:
        if (func_ov002_02257790(self, func_ov002_021ebe50) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) {
            data_ov002_022d008c.ready = 1;
        } else {
            func_ov002_021ae3a4(0x68);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov002_022d008c.ready == 0) return 0;
        func_ov002_022592c0(self->side, self->id, (int)func_ov002_021ebe50);
        return 0x7d;
    case 0x7d:
        if (func_ov002_0225930c() == 0) return 0x7f;
        a = data_ov002_022d008c.a;
        b = data_ov002_022d008c.b;
        c = data_ov002_022d008c.c;
        func_ov002_021e2a4c((int)&data_ov002_022d008c);
        func_ov002_021de3c0((int)self, a, b + c);
        func_ov002_021df728(self, 1 - self->side, func_ov002_021c8390(a, b + c));
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}



