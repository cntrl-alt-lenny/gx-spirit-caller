/* Set the scene up: clear video memory and the blend registers, map the banks, choose the four
 * background layers of both screens, load the text for the saved language, open the two halves of
 * the scene, and put the layers in order. Answers 1: done. */
typedef unsigned int u32;
typedef unsigned short u16;

#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))

extern void func_02094504(int value, void *dest, int size);
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_02005ee0(void);
extern void func_0201d5c0(int bg, int mode);
extern int func_0202adf8(int);
extern void func_0202ae1c(int language);
extern void func_0202c070(int language);
extern void func_02001d68(int language);
extern void func_0208c8b0(u32 mode);
extern void func_0208c8cc(u32 dispMode, u32 bgMode, u32 bg0As3d);
extern int func_0208cc90(void);
extern void func_0208cfa4(int banks);
extern void func_0208d030(int banks);
extern void func_0208d0bc(int banks);
extern void func_0208d138(int banks);
extern void func_0208d1e4(int banks);
extern void func_0208d6f4(int banks);
extern void func_0208d7ac(int banks);
extern void func_0208d8c0(int banks);
extern void func_0208da2c(int banks);
extern void func_0208e2f4(void *reg, int planes, int brightness);
extern void func_0208e318(int *reg, int plane1, int plane2, int ev1, int ev2);
typedef struct { u32 unused; u32 language : 3; u32 : 29; } SaveHeader;
extern SaveHeader data_02104f4c;

struct List;
extern char data_ov019_021b5e28[];
extern struct List data_ov019_021b5e70;
extern char data_ov019_021b6848[];
extern void func_02001a34(int);
extern int func_ov019_021b2ae8(struct List *ctx);
extern int func_ov019_021b4660(char *self);

int func_ov019_021b2280(void) {
    func_02094504(0xc0, (void *)0x07000000, 0x400);
    func_02094504(0xc0, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    REG16(0x04000050) = 0;
    REG16(0x04001050) = 0;
    func_0208e318((int *)0x04000050, 0, 0, 0, 0);
    func_0208e318((int *)0x04001050, 0, 0, 0, 0);
    func_0208e2f4((void *)0x04000050, 0, 0);
    func_0208e2f4((void *)0x04001050, 0, 0);
    {
        u16 power = REG16(0x04000304);
        power |= 0x8000;
        REG16(0x04000304) = power;
    }
    func_0208c8cc(1, 0, 0);

    func_0208da2c(1);
    func_0208d7ac(0x10);
    func_0208d8c0(2);
    func_0208d6f4(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d5c0(4, 2);
    REG16(0x0400000e) = (REG16(0x0400000e) & 0x43) | 0x1f80;
    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0x5d80;
    REG16(0x0400000a) = (REG16(0x0400000a) & 0x43) | 0x5b08;
    REG16(0x04000008) = (REG16(0x04000008) & 0x43) | 0x1a08;
    func_0208c8b0(0);
    func_0208d138(4);
    func_0208d030(0x80);
    func_0208d0bc(8);
    func_0208cfa4(0x100);
    REG32(0x04001000) = (REG32(0x04001000) & 0xffcfffef) | 0x200010;
    func_0201d5c0(9, 2);
    REG16(0x0400100e) = (REG16(0x0400100e) & 0x43) | 0x484;
    REG16(0x0400100c) = (REG16(0x0400100c) & 0x43) | 0x584;
    REG16(0x0400100a) = (REG16(0x0400100a) & 0x43) | 0x8004;
    REG16(0x04001008) = (REG16(0x04001008) & 0x43) | 0x8204;
    func_02005bfc(3);
    func_02005ee0();
    func_0202adf8((int)data_ov019_021b5e28);
    func_0202ae1c(data_02104f4c.language);
    func_0202c070(data_02104f4c.language);
    func_02001a34(6);
    func_02001d68(data_02104f4c.language);
    func_ov019_021b2ae8(&data_ov019_021b5e70);
    func_ov019_021b4660(data_ov019_021b6848);
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 1;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 1;
    REG16(0x04000008) = REG16(0x04000008) & ~3;
    REG16(0x0400100e) = (REG16(0x0400100e) & ~3) | 3;
    REG16(0x0400100c) = (REG16(0x0400100c) & ~3) | 2;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 1;
    REG16(0x04001008) = REG16(0x04001008) & ~3;
    return 1;
}
