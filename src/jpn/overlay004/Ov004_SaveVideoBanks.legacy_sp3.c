#include "../game/vram_banks.h"
#include "ov004_wifi.h"

/* Take the banks away from one use, and return which they were. */
extern int GX_DisableBankForLCDC(void);

void Ov004_SaveVideoBanks(void) {
    gOv004_OldVideoBanks.bg = Vram_DisableBgBanks();
    gOv004_OldVideoBanks.obj = Vram_DisableObjBanks();
    gOv004_OldVideoBanks.bgExtPltt = Vram_DisableBgExtPaletteBanks();
    gOv004_OldVideoBanks.objExtPltt = Vram_DisableObjExtPaletteBanks();
    gOv004_OldVideoBanks.tex = Vram_DisableTextureBanks();
    gOv004_OldVideoBanks.texPltt = Vram_DisableTexturePaletteBanks();
    gOv004_OldVideoBanks.clearImage = Vram_DisableClearImageBanks();
    gOv004_OldVideoBanks.subBg = Vram_DisableSubBgBanks();
    gOv004_OldVideoBanks.subObj = Vram_DisableSubObjBanks();
    gOv004_OldVideoBanks.subBgExtPltt = Vram_DisableSubBgExtPaletteBanks();
    gOv004_OldVideoBanks.subObjExtPltt = Vram_DisableSubObjExtPaletteBanks();
    gOv004_OldVideoBanks.arm7 = Vram_DisableArm7Banks();
    gOv004_OldVideoBanks.lcdc = GX_DisableBankForLCDC();
    GX_SetBankForARM7(gOv004_OldVideoBanks.arm7);
    Ov004_ClearVideoMemory();
}
