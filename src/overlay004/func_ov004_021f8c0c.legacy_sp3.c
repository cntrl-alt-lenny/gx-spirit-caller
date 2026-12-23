extern void func_ov004_02200aac(int a0, int a1);
extern void func_ov004_021ff92c(int *p);

struct Obj_02293c34 {
    char unk_00[0x98];
    int unk_98;
};

extern struct Obj_02293c34 *data_ov004_02293c34;

void func_ov004_021f8c0c(void) {
    func_ov004_02200aac(0, data_ov004_02293c34->unk_98);
    func_ov004_021ff92c((int *)&data_ov004_02293c34);
}
