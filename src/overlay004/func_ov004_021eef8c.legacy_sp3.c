typedef struct {
    char pad_00[0x15];
    unsigned char unk_15;
} Ov004State_02293bbc;

extern Ov004State_02293bbc *data_ov004_02293bbc;

extern int func_ov004_021fa838(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eeed8(void);

void func_ov004_021eef8c(void) {
    data_ov004_02293bbc->unk_15 = func_ov004_021fa838();
    switch (data_ov004_02293bbc->unk_15) {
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
    func_ov004_021e7958(func_ov004_021eeed8);
}
