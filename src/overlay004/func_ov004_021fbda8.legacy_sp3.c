typedef struct {
    char unk_00[0x80];
    char unk_80[4];
} Work_021fbda8;

extern Work_021fbda8 *data_ov004_02293c68;
extern int func_0209f070(void *a0, void (*callback)(), int a2);
extern void func_ov004_021fbd48();
extern void func_ov004_021fcc10(int code);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fbda8(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209f070(data_ov004_02293c68->unk_80, func_ov004_021fbd48, 2);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(0xa);
    return 0;
}
