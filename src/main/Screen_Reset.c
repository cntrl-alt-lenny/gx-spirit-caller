#include "game/scene2d.h"

#include <nitro/gx.h>

/* Reset the video memory banks before resetting the display modes. */
extern int func_0208cf58(void);
extern int func_0208ceac(void);
extern int func_0208cf44(void);
extern int func_0208ce98(void);
extern int func_0208cf20(void);
extern int func_0208cefc(void);
extern int GX_ResetBankForSubBGExtPltt(void);
extern int GX_ResetBankForSubOBJExtPltt(void);
extern int func_0208cee8(void);
extern int func_0208ced4(void);
extern int func_0208cec0(void);

void Screen_Reset(void) {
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

    REG_BG0OFS = 0;
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
}
