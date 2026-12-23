struct Obj02200acc;

struct Ctx02293b1c {
    char pad_0[0x114];
    void *unk_114;
    struct Obj02200acc *unk_118;
};

extern struct Ctx02293b1c *data_ov004_02293b1c;
extern void func_ov004_021fe484(void *obj);
extern void func_ov004_02200acc(struct Obj02200acc *obj, int value);
extern void func_ov004_021e4424(void);

void func_ov004_021e5bbc(void) {
    func_ov004_021fe484(data_ov004_02293b1c->unk_114);
    func_ov004_02200acc(data_ov004_02293b1c->unk_118, (int)func_ov004_021e4424);
}
