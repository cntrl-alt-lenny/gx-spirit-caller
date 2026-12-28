#include "ov004_wifi.h"

/* Take the banks away from one use, and return which they were. */
extern int Vram_DisableBgBanks(void);
extern int Vram_DisableObjBanks(void);
extern int Vram_DisableBgExtPaletteBanks(void);
extern int Vram_DisableObjExtPaletteBanks(void);
extern int Vram_DisableTextureBanks(void);
extern int Vram_DisableTexturePaletteBanks(void);
extern int Vram_DisableClearImageBanks(void);
extern int Vram_DisableSubBgBanks(void);
extern int Vram_DisableSubObjBanks(void);
extern int Vram_DisableSubBgExtPaletteBanks(void);
extern int Vram_DisableSubObjExtPaletteBanks(void);
extern int Vram_DisableArm7Banks(void);
extern int GX_DisableBankForLCDC(void);
extern void GX_SetBankForARM7(int banks);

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
