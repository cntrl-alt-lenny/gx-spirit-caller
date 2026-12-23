extern int func_ov004_021fed24(int which);
extern void func_ov004_021ff834(int screen, int planes);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021f5d64(void);

void func_ov004_021f60d8(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021ff834(0, 0x14);
    func_ov004_021e7944(0, 1);
    func_ov004_021e7958((int)func_ov004_021f5d64);
}
