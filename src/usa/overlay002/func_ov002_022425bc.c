typedef unsigned short u16;
struct Self { u16 f0; u16 side:1; };
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char pad[0x18]; int slot; };
struct Scratch { char pad[0xd70]; int d70, d74, d78; };
extern struct State data_ov002_022ce1a8;
extern struct Context data_ov002_022cd314;
extern int data_ov002_022cd664[];
extern struct Scratch data_ov002_022d008c;
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern void func_ov002_0223e12c(struct Self *self, int arg1);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_0228de2c(struct Self *self, int arg1, int arg2);
int func_ov002_022425bc(struct Self *self, int arg1) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_0223dbd0(self, data_ov002_022cd314.side, data_ov002_022cd314.slot);
        if (data_ov002_022cd664[self->side] == 1) {
            return func_ov002_0228de2c(self, arg1, self->f0);
        }
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (func_ov002_022576f4(self) == 0) return 1;
        func_ov002_0223e12c(self, arg1);
        func_ov002_02259274(self->side, self->f0, (int)func_ov002_022574e0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.d70, data_ov002_022d008c.d74 + data_ov002_022d008c.d78);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default: return 1;
    }
}
