#include "../game/scene2d.h"

#include <nitro/gx.h>

/* Reset the video memory banks before resetting the display modes. */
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

    REG_BG0OFS = 0;
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
}
