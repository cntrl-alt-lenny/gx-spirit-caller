typedef unsigned short u16;
struct Self {
    u16 id;
    u16 side : 1;
    u16 idx : 5;
    u16 type : 6;
    u16 rest : 4;
};
struct State { char pad[0x5b4]; int step; };
struct Input { char pad[0xb0]; u16 value; };
extern struct State data_ov002_022ce1a8;
extern struct Input data_ov002_022d0d8c;
extern void func_ov002_0226b1a8(int arg0, int arg1, int arg2);
extern void func_ov002_021df690(int arg0, int arg1);
extern int func_ov002_021d8fd0(int flag, int arg1, int arg2);

int func_ov002_021f90a0(struct Self *self) {
    int amount;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_0226b1a8(self->side, self->id, 0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        amount = data_ov002_022d0d8c.value * 1000;
        func_ov002_021df690(self->side, amount);
        func_ov002_021d8fd0(self->side, self->idx, amount);
        return 1;
    }
    return 0;
}
