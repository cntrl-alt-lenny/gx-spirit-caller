/* Screen_Reset: shutdown/reset sequence. 11 subsystem teardown calls,
 * then GX_SetGraphicsMode(1,0,0), GXS_SetGraphicsMode(0), then zero a block of
 * display MMIO. r1 reaches 0x4001010 via +0x1000 from the 0x4000010 base;
 * 0x4001014 is a separate literal (engine B block).
 */
#include <nitro/gx.h>

extern int func_0208ce70(void);
extern int func_0208cdc4(void);
extern int func_0208ce5c(void);
extern int func_0208cdb0(void);
extern int func_0208ce38(void);
extern int func_0208ce14(void);
extern int GX_ResetBankForSubBGExtPltt(void);
extern int GX_ResetBankForSubOBJExtPltt(void);
extern int func_0208ce00(void);
extern int func_0208cdec(void);
extern int func_0208cdd8(void);

void Screen_Reset(void) {
    volatile int *b = (volatile int *)0x4001014;

    func_0208ce70();
    func_0208cdc4();
    func_0208ce5c();
    func_0208cdb0();
    func_0208ce38();
    func_0208ce14();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    func_0208ce00();
    func_0208cdec();
    func_0208cdd8();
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
