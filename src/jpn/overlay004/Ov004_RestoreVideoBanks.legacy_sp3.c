#include "ov004_wifi.h"
#include <nitro/gx.h>
#include <nitro/pm.h>

/* Take the banks away from one use. */
extern int Vram_DisableBgBanks(void);
extern int Vram_DisableObjBanks(void);
extern int Vram_DisableSubBgBanks(void);
extern int Vram_DisableSubObjBanks(void);

extern void GX_SetBankForClearImage(int banks);

/* Gives the banks back to the uses that Ov004_SaveVideoBanks found. */
void Ov004_RestoreVideoBanks(void) {
    Vram_DisableBgBanks();
    Vram_DisableObjBanks();
    Vram_DisableSubBgBanks();
    Vram_DisableSubObjBanks();
    Ov004_ClearVideoMemory();

    GX_SetBankForBG(gOv004_OldVideoBanks.bg);
    GX_SetBankForOBJ(gOv004_OldVideoBanks.obj);
    GX_SetBankForBGExtPltt(gOv004_OldVideoBanks.bgExtPltt);
    GX_SetBankForOBJExtPltt(gOv004_OldVideoBanks.objExtPltt);
    GX_SetBankForTex(gOv004_OldVideoBanks.tex);
    GX_SetBankForTexPltt(gOv004_OldVideoBanks.texPltt);
    GX_SetBankForClearImage(gOv004_OldVideoBanks.clearImage);
    GX_SetBankForSubBG(gOv004_OldVideoBanks.subBg);
    GX_SetBankForSubOBJ(gOv004_OldVideoBanks.subObj);
    GX_SetBankForSubBGExtPltt(gOv004_OldVideoBanks.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(gOv004_OldVideoBanks.subObjExtPltt);
    GX_SetBankForLCDC(gOv004_OldVideoBanks.lcdc);

    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    REG_BG0OFS = 0;
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;

    PM_SetLCDPower(TRUE);
}
