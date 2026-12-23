typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
} Ov004Result;

extern void *func_0209e8d0(void *arg);
extern void func_ov004_021fbe00(Ov004Result *result);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int value);

void func_ov004_021fbd48(Ov004Result *result)
{
    int error;

    if (result->unk_02 != 0) {
        func_ov004_021fcc10(result->unk_02);
        func_ov004_021fcc30(0xa);
        return;
    }
    error = (int)func_0209e8d0(func_ov004_021fbe00);
    if (error != 0) {
        func_ov004_021fcc10(error);
        func_ov004_021fcc30(0xa);
        return;
    }
    func_ov004_021fcc30(1);
}
