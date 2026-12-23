typedef unsigned short u16;
typedef unsigned int u32;

extern char data_ov004_0220ac64[];
extern char data_ov004_0220ac78[];
extern char data_ov004_0220ac90[];
extern char data_ov004_0220aca8[];
extern void func_0208ff1c(void *a, int b, u32 n);
extern void func_0208f7e8(void *a, int b, u32 c);
extern void func_0208ffec(void *src, int off, u32 n);
extern void func_0208fb28(void *a, int b, u32 c);
extern void func_ov004_021e3b10(void *a, void (*fn)(void *, int, u32));

void func_ov004_021eea54(void)
{
    func_ov004_021e3b10(data_ov004_0220ac64, func_0208ff1c);
    func_ov004_021e3b10(data_ov004_0220ac78, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220ac90, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220aca8, func_0208fb28);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
