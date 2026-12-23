/* Set the scene up: clear video memory, map the banks, choose the layers of both screens, load
 * the text for the saved language when this is the first step, and open the two panes. Answers 1:
 * done. */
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
extern void func_0208c884(u16 *reg, int brightness);
extern void func_0208c8b0(u32 mode);
extern void func_0208c8cc(u32 dispMode, u32 bgMode, u32 bg0As3d);
extern int func_0208cc90(void);
extern void func_0208cfa4(int banks);
extern void func_0208d0bc(int banks);
extern void func_0208d138(int banks);
extern void func_0208d1e4(int banks);
extern void func_0208d6f4(int banks);
extern void func_0208d7ac(int banks);
extern void func_0208d8c0(int banks);
extern void func_0208da2c(int banks);
typedef struct { u32 unused; u32 language : 3; u32 : 29; } SaveHeader;
extern SaveHeader data_02104f4c;

/* One object: other files (func_ov014_021b274c, Ov014_UpdatePanes) reach +0x44 through its start
 * too, and the text part is the 60 bytes func_0202adf8 clears. symbols.txt also names the text
 * part on its own (data_ov014_021b5048), so its address is taken under that name. */
typedef struct { int step, timer; char text[60]; int textLoaded; } Ov014Work;
extern Ov014Work data_ov014_021b5040;
extern char data_ov014_021b5048[];               /* data_ov014_021b5040.text */
extern char data_ov014_021b5088[];
extern char data_ov014_022350f4[];
extern char data_ov014_02235094[];
extern void func_0200197c(int, void *, int);
extern void func_02001bc8(u16 *out, u16 c1, u16 c2);
extern void func_02094550(void *src, void *dest, int size);
extern void func_0208c940(void);
extern int func_ov014_021b274c(char *self);
extern int func_ov014_021b3c20(void *);

int func_ov014_021b2280(void) {
    u16 palette[16];

    func_02094504(0xc0, (void *)0x07000000, 0x400);
    func_02094504(0xc0, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    {
        u16 power = REG16(0x04000304);
        power |= 0x8000;
        REG16(0x04000304) = power;
    }
    func_0208c8cc(1, 0, 0);

    func_0208da2c(6);
    func_0208d7ac(0x10);
    func_0208d8c0(1);
    func_0208d6f4(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d5c0(4, 2);
    REG16(0x0400000e) = (REG16(0x0400000e) & 0x43) | 0xf80;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
    func_0208c8b0(0);
    func_0208d138(0x80);
    func_0208d0bc(8);
    func_0208cfa4(0x100);
    REG32(0x04001000) = (REG32(0x04001000) & 0xffcfffef) | 0x200010;
    func_0201d5c0(9, 2);
    REG16(0x0400100e) = (REG16(0x0400100e) & 0x43) | 0xf00;
    REG16(0x0400100e) = (REG16(0x0400100e) & ~3) | 3;
    REG16(0x0400100c) = (REG16(0x0400100c) & 0x43) | 0xe00;
    REG16(0x0400100c) = (REG16(0x0400100c) & ~3) | 2;
    REG16(0x0400100a) = (REG16(0x0400100a) & 0x43) | 0x8d00;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 1;
    REG16(0x04001008) = (REG16(0x04001008) & 0x43) | 0x8b00;
    REG16(0x04001008) = REG16(0x04001008) & ~3;
    REG32(0x04000000) &= ~0x1f00;
    func_0208c940();
    REG32(0x04001000) &= ~0x1f00;
    REG32(0x04001000) |= 0x10000;
    func_02005bfc(3);
    func_02005ee0();
    data_ov014_021b5040.textLoaded = 0;
    if (data_ov014_021b5040.step == 0) {
        func_0202adf8((int)data_ov014_021b5048);
        func_0202ae1c(data_02104f4c.language);
        func_0202c070(data_02104f4c.language);
        data_ov014_021b5040.textLoaded = 1;
    }
    func_0200197c(4, data_ov014_021b5088, 0x80000);
    func_02001d68(data_02104f4c.language);
    func_02001bc8(palette, 0x7fff, 0x810);
    func_02094550(palette, (void *)0x05000400, 0x20);
    func_0208c884((u16 *)0x0400006c, -16);
    func_0208c884((u16 *)0x0400106c, -16);
    if (data_ov014_021b5040.textLoaded == 0)
        func_ov014_021b3c20(data_ov014_022350f4);
    func_ov014_021b274c(data_ov014_02235094);
    data_ov014_021b5040.step = 0;
    return 1;
}
