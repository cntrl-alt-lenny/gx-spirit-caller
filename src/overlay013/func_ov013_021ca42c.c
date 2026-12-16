typedef unsigned short u16;
typedef unsigned int u32;
extern char *GetSystemWork(void);
extern void func_020018d4(int mask);
extern void func_02005800(int value);
extern void func_0201c198(int value);
extern char *func_0202c0c0(int id);
extern void func_0208c940(void);
extern void func_ov000_021ab4bc(int idx,int val);
extern void func_ov000_021ace2c(unsigned int v);
extern void func_ov000_021ace84(unsigned int v);
extern void func_ov000_021acebc(void);
extern int func_ov000_021ad3e8(void);
extern void func_ov000_021adb70(void);
extern void func_ov000_021adc30(unsigned int v);
extern void func_ov000_021add44(char *text,int mode);
extern void func_ov000_021aed18(unsigned int v);
extern void func_ov000_021af338(unsigned int v);
extern void func_ov000_021af368(int v);
extern void func_ov000_021af3d0(unsigned int v);
/* Original supplies no callback argument although the existing C takes one. */
extern int func_ov002_021b1200();
extern void func_ov013_021ca15c(int mode);
extern void func_ov013_021ca2b8(int mode);
extern void func_ov013_021c9d60(void);
extern void func_ov000_021b282c(int mode);
extern int func_ov000_021b142c(void);
extern void func_ov000_021b284c(void);
extern char data_021040ac[];
struct Work { char pad[0x168]; unsigned low:16; unsigned mode:2; unsigned rest:14; };
extern struct Work data_ov013_021cbc3c;
struct System { char pad[0x900]; unsigned low:9; unsigned mode:2; unsigned rest:21; };
int func_ov013_021ca42c(void) {
    struct Work *work = &data_ov013_021cbc3c;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & 0x43) | 0x3e90;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x2484;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    func_ov013_021ca15c(0);
    func_ov000_021ab4bc(1,2);
    func_ov000_021acebc();
    func_ov000_021ace84(1);
    func_ov000_021aed18(1);
    func_ov000_021af3d0(1);
    func_ov000_021ad3e8();
    func_ov000_021adc30(9);
    func_ov000_021adb70();
    func_ov000_021af338(12);
    func_ov000_021af368(0x120);
    func_ov000_021ace2c(1);
    *(volatile u16 *)0x0400000c &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 1;
    if (*(int *)(data_021040ac+0x3c) == 0) {
        func_ov013_021ca2b8(work->mode);
        func_ov000_021add44(func_0202c0c0(0x709),0);
    }
    func_020018d4(0xc0);
    func_ov002_021b1200();
    func_02005800((int)func_ov013_021c9d60);
    func_0208c940();
    *(volatile u32 *)0x04001000 |= 0x10000;
    func_ov000_021b282c(2);
    if (func_ov000_021b142c()) {
        if (((struct System *)GetSystemWork())->mode) {
            *(u32 *)(GetSystemWork()+0x900) &= ~0x600;
        } else {
            func_ov000_021b284c();
        }
    }
    func_0201c198(3);
    return 1;
}
