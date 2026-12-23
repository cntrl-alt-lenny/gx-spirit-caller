typedef struct {
    char unk_0[0x1e2a1];
    unsigned char unk_1e2a1;
} Ov004Work;

extern Ov004Work *data_ov004_02293b54;

extern int func_ov004_021fdac0(void);
extern void func_ov004_02200aac(int index, int arg);

void func_ov004_021e8314(int arg)
{
    if (!func_ov004_021fdac0()) {
        return;
    }
    data_ov004_02293b54->unk_1e2a1 = 1;
    func_ov004_02200aac(0, arg);
}
