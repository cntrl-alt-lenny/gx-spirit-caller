typedef unsigned short u16;
struct Self {
    u16 f0;
    u16 b0 : 1;
    u16 rest : 15;
};
struct Self02243508;
struct State { char pad[0x5b8]; int phase; };
struct Command { char pad[0xd70]; int side; int slot; int extra; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern int func_ov002_022579d0(int a, int b);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern int func_ov002_02243420(struct Self02243508 *self, int arg1, int arg2);

int func_ov002_022434c0(struct Self *self) {
    switch (data_ov002_022ce1a8.phase) {
    case 0:
        if (func_ov002_022579d0((int)self, 1 - self->b0) < 2) return 0;
        if (func_ov002_022579d0((int)self, self->b0) < 1) return 0;
        func_ov002_021ae320(self->b0, 0x64);
        func_ov002_02259274(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 2:
        func_ov002_02259274(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 4:
        func_ov002_021ae320(self->b0, 0x7c);
        func_ov002_02259274(self->b0, self->f0, (int)func_ov002_02243420);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.side, data_ov002_022d008c.slot + data_ov002_022d008c.extra);
            data_ov002_022ce1a8.phase++;
            return 0;
        }
        data_ov002_022ce1a8.phase--;
        return 0;
    }
    return 1;
}
