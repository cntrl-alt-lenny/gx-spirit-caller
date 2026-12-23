extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021f92a4(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f5e78(void);

void func_ov004_021f5f34(void)
{
    int value;

    func_ov004_021e78e0(0, &value);
    if (value != 0) {
        func_ov004_021f92a4();
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021f5e78);
}
