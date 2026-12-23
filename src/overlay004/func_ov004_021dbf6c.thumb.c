#pragma thumb on
extern int _s32_div_f(int a, int b);
extern void func_ov004_021dbe68(unsigned char *p, unsigned char *q, int n);
void func_ov004_021dbf6c(unsigned char *a, int b, unsigned char *c) {
    int h = _s32_div_f(b, 2);
    func_ov004_021dbe68(c, a + h, h);
    func_ov004_021dbe68(c + h, a, h);
    func_ov004_021dbe68(a, c, b);
}
