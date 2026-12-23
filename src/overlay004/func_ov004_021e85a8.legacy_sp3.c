typedef struct {
    int a, b, c;
} Vec3;

extern Vec3 *data_ov004_02293b58;

extern void *func_ov004_021ff97c(int size, int arg1);
extern int func_ov004_021df240(int a, int b, void (*c)(Vec3 *), void (*d)(void), void (*e)(void), int f);
extern void func_ov004_021e8460(void);
extern void func_ov004_021e846c(void);
extern void func_ov004_021e847c(Vec3 *src);
extern void func_02093bfc(void);
extern void func_02091768(unsigned int delay);

void func_ov004_021e85a8(void)
{
    data_ov004_02293b58 = func_ov004_021ff97c(0xc, -4);
    if (func_ov004_021df240(0xf, 0x40, func_ov004_021e847c, func_ov004_021e846c, func_ov004_021e8460, 0x800) != 1)
        func_02093bfc();
    func_02091768(0xa);
}
