extern int data_ov004_02293b58;
extern int func_ov004_021df188(void);
extern void func_02093bfc(void);
extern void func_ov004_021ff92c(int *p);

void func_ov004_021e857c(void) {
    if (func_ov004_021df188() != 1) {
        func_02093bfc();
    }
    func_ov004_021ff92c(&data_ov004_02293b58);
}
