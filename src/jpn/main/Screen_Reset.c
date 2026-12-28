#include "../game/scene2d.h"

#include <nitro/gx.h>

/* Reset the video memory banks before resetting the display modes. */
extern int Vram_ResetBgBanks(void);
extern int Vram_ResetSubBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetSubObjBanks(void);
extern int Vram_ResetBgExtPaletteBanks(void);
extern int Vram_ResetObjExtPaletteBanks(void);
extern int GX_ResetBankForSubBGExtPltt(void);
extern int GX_ResetBankForSubOBJExtPltt(void);
extern int Vram_ResetTextureBanks(void);
extern int Vram_ResetTexturePaletteBanks(void);
extern int Vram_ResetClearImageBanks(void);

void Screen_Reset(void) {
    Vram_ResetBgBanks();
    Vram_ResetSubBgBanks();
    Vram_ResetObjBanks();
    Vram_ResetSubObjBanks();
    Vram_ResetBgExtPaletteBanks();
    Vram_ResetObjExtPaletteBanks();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    Vram_ResetTextureBanks();
    Vram_ResetTexturePaletteBanks();
    Vram_ResetClearImageBanks();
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
