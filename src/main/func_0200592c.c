/* func_0200592c: shutdown/reset sequence. 11 subsystem teardown calls,
 * then GX_SetGraphicsMode(1,0,0), GXS_SetGraphicsMode(0), then zero a block of
 * display MMIO. r1 reaches 0x4001010 via +0x1000 from the 0x4000010 base;
 * 0x4001014 is a separate literal (engine B block).
 */
#include <nitro/gx.h>

extern void func_0208cf58(void);
extern void func_0208ceac(void);
extern void func_0208cf44(void);
extern void func_0208ce98(void);
extern void func_0208cf20(void);
extern void func_0208cefc(void);
extern void GX_ResetBankForSubBGExtPltt(void);
extern void GX_ResetBankForSubOBJExtPltt(void);
extern void func_0208cee8(void);
extern void func_0208ced4(void);
extern void func_0208cec0(void);

void func_0200592c(void) {
    volatile int *b = (volatile int *)0x4001014;

    func_0208cf58();
    func_0208ceac();
    func_0208cf44();
    func_0208ce98();
    func_0208cf20();
    func_0208cefc();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    func_0208cee8();
    func_0208ced4();
    func_0208cec0();
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);

    *(volatile int *)0x4000010 = 0;
    *(volatile int *)0x4000014 = 0;
    *(volatile int *)0x4000018 = 0;
    *(volatile int *)0x400001c = 0;
    *(volatile int *)0x4001010 = 0;
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
}
