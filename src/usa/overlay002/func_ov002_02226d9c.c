typedef unsigned short u16;
struct Self { u16 id; u16 bit:1; u16 value:5; u16 rest:10; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int state; };
struct Counts { char pad[0xb0]; u16 a,b; };
struct Result { char pad[0xd44]; unsigned mask; char pad2[0x28]; int a,b,c; };
extern struct State data_ov002_022ce1a8;
extern struct Counts data_ov002_022d0d8c;
extern struct Result data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern int func_ov002_021e9d68(void *, int, int);
extern void func_ov002_0226b184(int arg0, int arg1, int arg2);
extern int func_ov002_02257844(void *self, int player, int (*fn)(void *, int, int));
extern void func_ov002_021ae5c4(int p, unsigned int b, unsigned int c);
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
int func_ov002_02226d9c(struct Self *self) {
    unsigned a, b;
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 128:
        func_ov002_0226b184(self->bit, self->value, 2);
        return 127;
    case 127:
        b = data_ov002_022d0d8c.b;
        a = data_ov002_022d0d8c.a;
        if (a != b) {
            if (data_ov002_022cd664[self->bit] == 1) {
                if (a <= b) a = b;
                self->choice = a;
                if (func_ov002_02257844(self, 1-self->bit, func_ov002_021e9d68)) {
                    data_ov002_022d008c.mask = 1 << a;
                } else {
                    b = data_ov002_022d0d8c.b;
                    a = data_ov002_022d0d8c.a;
                    if (a >= b) a = b;
                    data_ov002_022d008c.mask = 1 << a;
                }
            } else {
                func_ov002_021ae5c4(0x140, 1, (1 << a) + (1 << b));
            }
        } else {
            data_ov002_022d008c.mask = 1 << a;
        }
        return 126;
    case 126:
        for (i = 1; i <= 6; i++) {
            if (data_ov002_022d008c.mask & (1 << i)) self->choice = i;
        }
        if (func_ov002_02257790(self, func_ov002_021e9d68) == 0) return 0;
        func_ov002_021ae320(self->bit, 0x6d);
        func_ov002_02259274(self->bit, self->id, (int)func_ov002_021e9d68);
        return 125;
    case 125:
        if (func_ov002_0225930c() == 0) return 126;
        func_ov002_021de3c0((int)self, data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c);
        return 0;
    default:
        return 0;
    }
}


