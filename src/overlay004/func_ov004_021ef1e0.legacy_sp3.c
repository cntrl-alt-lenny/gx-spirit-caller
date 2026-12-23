typedef struct {
    unsigned char unk_00[0x15];
    unsigned char mode;
} Data02293bbc;

extern Data02293bbc *data_ov004_02293bbc;
extern int func_ov004_021e7258(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);
extern void func_ov004_021eecb0(void);
extern void func_ov004_021eef8c(void);
extern void func_ov004_021ef138(void);

void func_ov004_021ef1e0(void)
{
    if (func_ov004_021e7258() != 0) {
        return;
    }
    if (data_ov004_02293bbc->mode == 0) {
        func_ov004_021e7958(func_ov004_021ef138);
    } else if (data_ov004_02293bbc->mode == 2) {
        func_ov004_021fa898(6, 3, 1, -1, 0);
        func_ov004_021e7958(func_ov004_021eecb0);
    } else {
        func_ov004_021fa898(0x47, 2, 1, -1, 0);
        func_ov004_021e7958(func_ov004_021eef8c);
    }
}
