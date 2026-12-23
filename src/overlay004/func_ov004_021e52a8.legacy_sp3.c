struct Obj_02293b1c {
    char unk_00[0x11d];
    unsigned char unk_11d;
};

extern struct Obj_02293b1c *data_ov004_02293b1c;
extern void func_ov004_021e4aec(int value);
extern void func_ov004_021f8be8(int value);

void func_ov004_021e52a8(void) {
    func_ov004_021e4aec(data_ov004_02293b1c->unk_11d != 1);
    func_ov004_021f8be8(1);
}
