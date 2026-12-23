typedef unsigned short u16;
struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
struct Scratch { char pad0[0xd44]; int d44; char pad1[0x28]; int d70, d74, d78; };
extern struct State data_ov002_022ce1a8;
extern struct Scratch data_ov002_022d008c;
extern int func_ov002_022576f4(void *self);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern int func_ov002_021bbb78(int player, int attr);
extern int func_ov002_021ae3a4(int x);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
int func_ov002_02242b58(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (func_ov002_022576f4(self) == 0) return 1;
        func_ov002_021ae320(self->side, 0x6f);
        func_ov002_02259274(self->side, self->f0, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.d70, data_ov002_022d008c.d74 + data_ov002_022d008c.d78);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    case 2:
        if (func_ov002_022576f4(self) <= 1) return 1;
        if (func_ov002_021bbb78(self->side, 0xf) == 0) return 1;
        func_ov002_021ae3a4(0x75);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (data_ov002_022d008c.d44 == 0) return 1;
        func_ov002_02259274(self->side, self->f0, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 4:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.d70, data_ov002_022d008c.d74 + data_ov002_022d008c.d78);
            return 1;
        } else {
            data_ov002_022ce1a8.state -= 2;
            return 0;
        }
    }
    return 0;
}
