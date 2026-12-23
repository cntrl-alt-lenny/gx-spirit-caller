/* Set the scene up: clear its state, video memory, sprites and palettes, pick the screens and
 * memory banks (sprites on both screens, the 3D engine on the main one), and set the 3D engine's
 * control bits. Answers 1: done. */
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;

#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))

extern int data_ov001_021ca340;
extern void func_02005910(void);
extern void func_02005be0(int flags);
extern int func_0208cba8(void);
extern void func_ov000_021ab13c(void);
extern void func_ov000_021ab440(int screen, int value);
extern void func_ov000_021ab4cc(int screen, int value);
extern void func_ov000_021ab818(void);

int func_ov001_021c9c80(void) {
    Fill32(0, &data_ov001_021ca340, 4);
    REG16(0x04000304) &= ~0x8000;
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    func_ov000_021ab13c();
    REG32(0x04000000) &= ~0x1f00;
    REG32(0x04001000) &= ~0x1f00;
    func_ov000_021ab440(0, 1);
    func_ov000_021ab440(1, 1);
    func_ov000_021ab4cc(0, -16);
    func_ov000_021ab4cc(1, -16);
    func_ov000_021ab818();
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);
    REG32(0x04000000) &= ~0x07000000;
    REG32(0x04000000) &= ~0x38000000;
    REG16(0x04000060) &= ~0x3002;
    REG16(0x04000060) = (REG16(0x04000060) & ~0x3000) | 0x10;
    REG16(0x04000060) &= (u16)~0x3004;     /* needs the cast; the line above must not have it */
    REG16(0x04000060) = (REG16(0x04000060) & ~0x3000) | 8;
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GXS_SetGraphicsMode(0);
    func_02005be0(1);
    func_02005be0(2);
    return 1;
}
