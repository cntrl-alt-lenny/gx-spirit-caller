typedef unsigned short u16;
typedef unsigned int u32;
extern void func_02094410(int value, void *dst, unsigned int size);
extern void func_02005910(void);
extern void func_0208d0fc(int a0);
extern int func_0208cba8(void);
extern void func_0208d944(int v);
extern void func_0208d7d8(int v);
extern void func_0208d408(int v);
extern void func_0208d314(int v);
extern void func_0208d050(int v);
extern void func_0208cf48(int v);
extern void func_0208c7e4(u32 a, u32 b, u32 c);
extern void func_0208c7c8(unsigned int v);
extern void func_0208d6c4(int v);
extern void func_0208d60c(int v);
extern void func_0208cfd4(int v);
extern void func_0208cebc(int v);
extern void func_0208c858(void);
extern int func_02021010(void);
extern int func_0202113c(int idx, int b);
extern int func_02021160(int idx, int b);
extern void func_0200acf0(int id);
extern int func_0200f838(int a, int b, int c, int d, int e);
extern void func_020057ac(int a, int b);
extern int data_02103cc0;
extern int data_020c3d68;
extern int data_ov021_021acda0[];

int func_ov021_021aa4ec(int mode)
{
    func_02094410(0xc0, (void *)0x07000000, 0x400);
    func_02094410(0xc0, (void *)0x07000400, 0x400);
    func_02094410(0, (void *)0x05000000, 0x400);
    func_02094410(0, (void *)0x05000400, 0x400);
    func_02005910();
    func_0208d0fc(0x1ff);
    func_02094410(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    if (mode != 0) {
        func_0208d944(0x60);
        func_0208d7d8(2);
        func_0208d408(9);
        func_0208d314(0x10);
        func_0208d050(4);
        func_0208cf48(0x80);
        func_0208c7e4(1, 0, 1);
        func_0208c7c8(0);
    } else {
        func_0208d944(1);
        func_0208d7d8(2);
        func_0208d6c4(0x20);
        func_0208d60c(0x40);
        func_0208d050(4);
        func_0208cfd4(8);
        func_0208cf48(0x80);
        func_0208cebc(0x100);
        func_0208c7e4(1, 0, 0);
        func_0208c7c8(0);
    }
    *(u16 *)0x04000304 &= ~0x8000;
    *(u32 *)0x04000000 &= ~0x1f00;
    func_0208c858();
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 |= 0x10000;
    data_02103cc0 = 1;
    data_020c3d68 = 0;
    func_02021010();
    func_0202113c(0, 1);
    func_0202113c(1, mode == 0 ? 1 : 0);
    func_02021160(3, 0x20);
    if (mode != 0) {
        func_0200acf0(0x20);
        func_0200f838(9, 0x10, 0x18000, 0, 0x3000);
    }
    func_020057ac(0x14, 1);
    data_ov021_021acda0[2] = mode;
    return 1;
}

