typedef struct {
    unsigned char unk_00[0x2a];
    unsigned char unk_2a;
} Work;

extern Work *data_ov004_02293bb8;
extern signed char func_ov004_021fa838(void);
extern void func_ov004_021f8be8(int value);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021ee280(void);

void func_ov004_021ee330(void) {
    data_ov004_02293bb8->unk_2a = func_ov004_021fa838();
    switch (data_ov004_02293bb8->unk_2a) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_ov004_021f8be8(0xe);
        break;
    default:
        return;
    }
    func_ov004_021fa84c();
    func_ov004_021e7958((int)func_ov004_021ee280);
}
