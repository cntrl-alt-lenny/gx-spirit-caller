typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
extern int data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];
extern int data_ov002_022d008c[];
extern int func_ov002_022576f4(void *self);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_0228de2c(struct Self *self, void *other, int id);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
int func_ov002_02241c1c(struct Self *self, void *other) {
    switch (data_ov002_022ce1a8[0x16e]) {
    case 0:
        if (func_ov002_022576f4(self) < 2) return 1;
        func_ov002_021ae320(self->player, 0x92);
        if (data_ov002_022cd664[self->player] == 1) {
            func_ov002_0228de2c(self, other, self->id);
            data_ov002_022ce1a8[0x16e] += 2;
            return 0;
        }
        func_ov002_02259274(self->player, self->id, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 2:
        func_ov002_021ae320(self->player, 0x93);
        func_ov002_02259274(self->player, self->id, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 1:
    case 3:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c[0x35c], data_ov002_022d008c[0x35d] + data_ov002_022d008c[0x35e]);
            data_ov002_022ce1a8[0x16e]++;
            return 0;
        }
        data_ov002_022ce1a8[0x16e]--;
        return 0;
    default:
        return 1;
    }
}
