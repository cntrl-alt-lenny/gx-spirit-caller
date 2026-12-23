/* Set the scene up: clear its state, video memory, sprites and palettes, pick the screens and
 * memory banks (sprites on both screens, the 3D engine on the main one), and set the 3D engine's
 * control bits. Answers 1: done. */
typedef unsigned int u32;
typedef unsigned short u16;

#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))

extern int data_ov001_021ca420;
extern void Fill32(int value, void *dest, int size);
extern void func_02094504(int value, void *dest, int size);
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_0208c884(u16 *reg, int brightness);
extern void func_0208c8b0(u32 mode);
extern void func_0208c8cc(u32 dispMode, u32 bgMode, u32 bg0As3d);
extern int func_0208cc90(void);
extern void func_0208d0bc(int banks);
extern void func_0208d138(int banks);
extern void func_0208d1e4(int banks);
extern void func_0208d8c0(int banks);
extern void func_0208da2c(int banks);
extern void func_ov000_021ab21c(void);
extern void func_ov000_021ab520(int screen, int value);
extern void func_ov000_021ab5ac(int screen, int value);
extern void func_ov000_021ab8f8(void);

int func_ov001_021c9d60(void) {
    Fill32(0, &data_ov001_021ca420, 4);
    REG16(0x04000304) &= ~0x8000;
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    func_02094504(0xc0, (void *)0x07000000, 0x400);
    func_02094504(0xc0, (void *)0x07000400, 0x400);
    func_02094504(0, (void *)0x05000000, 0x400);
    func_02094504(0, (void *)0x05000400, 0x400);
    func_ov000_021ab21c();
    REG32(0x04000000) &= ~0x1f00;
    REG32(0x04001000) &= ~0x1f00;
    func_ov000_021ab520(0, 1);
    func_ov000_021ab520(1, 1);
    func_ov000_021ab5ac(0, -16);
    func_ov000_021ab5ac(1, -16);
    func_ov000_021ab8f8();
    func_0208c884((u16 *)0x0400006c, 0);
    func_0208c884((u16 *)0x0400106c, 0);
    func_0208da2c(1);
    func_0208d8c0(2);
    func_0208c8cc(1, 0, 0);
    REG32(0x04000000) &= ~0x07000000;
    REG32(0x04000000) &= ~0x38000000;
    REG16(0x04000060) &= ~0x3002;
    REG16(0x04000060) = (REG16(0x04000060) & ~0x3000) | 0x10;
    REG16(0x04000060) &= (u16)~0x3004;     /* needs the cast; the line above must not have it */
    REG16(0x04000060) = (REG16(0x04000060) & ~0x3000) | 8;
    func_0208d138(4);
    func_0208d0bc(8);
    func_0208c8b0(0);
    func_02005bfc(1);
    func_02005bfc(2);
    return 1;
}
