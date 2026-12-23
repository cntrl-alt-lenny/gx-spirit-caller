typedef unsigned short u16;
typedef unsigned int u32;

extern char data_ov004_0220aa6c[];
extern void func_0208fb28(void *a, int b, u32 c);
extern void func_ov004_021e3b10(void *src, void (*callback)(void *a, int b, u32 c));

void func_ov004_021e9384(void) {
    func_ov004_021e3b10(data_ov004_0220aa6c, func_0208fb28);
    *(u16 *)0x04001008 = (*(u16 *)0x04001008 & ~3) | 3;
    *(u16 *)0x0400100a = (*(u16 *)0x0400100a & ~3) | 3;
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & ~3) | 3;
}
