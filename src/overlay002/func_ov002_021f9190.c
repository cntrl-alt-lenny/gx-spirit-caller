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
extern struct State data_ov002_022ce288;
extern struct Input data_ov002_022d0e6c;
extern void func_ov002_0226b298(int arg0, int arg1, int arg2);
extern void func_ov002_021df780(int arg0, int arg1);
extern int func_ov002_021d90c0(int flag, int arg1, int arg2);

int func_ov002_021f9190(struct Self *self) {
    int amount;
    switch (data_ov002_022ce288.step) {
    case 0:
        func_ov002_0226b298(self->side, self->id, 0);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        amount = data_ov002_022d0e6c.value * 1000;
        func_ov002_021df780(self->side, amount);
        func_ov002_021d90c0(self->side, self->idx, amount);
        return 1;
    }
    return 0;
}
