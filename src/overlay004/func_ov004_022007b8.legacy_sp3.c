extern void func_0208d1e4(int a0);
extern void func_02094504(int a, void *b, int c);
extern int func_0208cc90(void);

void func_ov004_022007b8(void)
{
    func_0208d1e4(0x1f3);
    func_02094504(0, (void *)0x06800000, 0x40000);
    func_02094504(0, (void *)0x06880000, 0x24000);
    func_0208cc90();
    func_02094504(0x200, (void *)0x07000000, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0x200, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
}
