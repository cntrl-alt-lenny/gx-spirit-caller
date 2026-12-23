typedef struct {
    unsigned char unk_00[0x14];
    int unk_14;
} Work;

extern Work *data_ov004_02293c44;
extern void func_ov004_021fa1c0(void *obj);
extern void func_ov004_02200aac(int index, int value);
extern int func_ov004_02200b60(int a, void (*func)(void *), int c, int d);

void func_ov004_021fa84c(void) {
    func_ov004_02200aac(0, data_ov004_02293c44->unk_14);
    data_ov004_02293c44->unk_14 = func_ov004_02200b60(1, func_ov004_021fa1c0, 0, 0x78);
}
