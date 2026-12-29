/* game/vram_banks.h: which VRAM banks serve which use (GX_SetBankFor...).
 *
 * A mask of banks has bit 0 for bank A up to bit 8 for bank I. A bank's control register holds, from
 * the top: bit 7 on, bits 3-4 the place inside the use, bits 0-2 the use. The registers are public
 * knowledge of the hardware. */
#ifndef GAME_VRAM_BANKS_H_
#define GAME_VRAM_BANKS_H_

#include "game/types.h"

enum {
    VRAM_BANK_A = 0x001,
    VRAM_BANK_B = 0x002,
    VRAM_BANK_C = 0x004,
    VRAM_BANK_D = 0x008,
    VRAM_BANK_E = 0x010,
    VRAM_BANK_F = 0x020,
    VRAM_BANK_G = 0x040,
    VRAM_BANK_H = 0x080,
    VRAM_BANK_I = 0x100
};

/* gVramBankState: the mask of the banks that each use has. */
enum {
    VRAM_USE_LCDC, /* the banks that have no other use */
    VRAM_USE_BG,
    VRAM_USE_OBJ,
    VRAM_USE_ARM7,
    VRAM_USE_TEX,
    VRAM_USE_TEX_PLTT,
    VRAM_USE_CLEAR_IMAGE,
    VRAM_USE_BG_EXT_PLTT,
    VRAM_USE_OBJ_EXT_PLTT,
    VRAM_USE_SUB_BG,
    VRAM_USE_SUB_OBJ,
    VRAM_USE_SUB_BG_EXT_PLTT,
    VRAM_USE_SUB_OBJ_EXT_PLTT
};

extern u16 gVramBankState[];

#define REG_VRAMCNT_ABCD (*(volatile u32 *)0x04000240) /* A to D at once */
#define REG_VRAMCNT_A (*(volatile u8 *)0x04000240)
#define REG_VRAMCNT_B (*(volatile u8 *)0x04000241)
#define REG_VRAMCNT_C (*(volatile u8 *)0x04000242)
#define REG_VRAMCNT_D (*(volatile u8 *)0x04000243)
#define REG_VRAMCNT_E (*(volatile u8 *)0x04000244)
#define REG_VRAMCNT_F (*(volatile u8 *)0x04000245)
#define REG_VRAMCNT_G (*(volatile u8 *)0x04000246)
#define REG_VRAMCNT_HI (*(volatile u16 *)0x04000248) /* H and I at once */
#define REG_VRAMCNT_H (*(volatile u8 *)0x04000248)
#define REG_VRAMCNT_I (*(volatile u8 *)0x04000249)

extern void GX_SetBankForARM7(int banks);
extern void GX_SetBankForClearImage(int banks);
extern void Vram_BeginSubBgPaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern int Vram_DisableArm7Banks(void);
extern int Vram_DisableBgBanks(void);
extern int Vram_DisableBgExtPaletteBanks(void);
extern int Vram_DisableClearImageBanks(void);
extern int Vram_DisableObjBanks(void);
extern int Vram_DisableObjExtPaletteBanks(void);
extern int Vram_DisableSubBgBanks(void);
extern int Vram_DisableSubBgExtPaletteBanks(void);
extern int Vram_DisableSubObjBanks(void);
extern int Vram_DisableSubObjExtPaletteBanks(void);
extern int Vram_DisableTextureBanks(void);
extern int Vram_DisableTexturePaletteBanks(void);
extern void Vram_EndSubBgPaletteLoad(void);
extern void Vram_EndSubSpritePaletteLoad(void);
extern unsigned int Vram_GetBgExtPaletteBanks(void);
extern void Vram_LoadBg0Tiles(void *src, int offset, u32 size);
extern void Vram_LoadSubBg0Tiles(void *src, int offset, u32 size);
extern void Vram_LoadSubBg2Map(const void *src, int offset, u32 size);
extern void Vram_LoadSubBg2Tiles(void *src, int offset, u32 size);
extern void Vram_LoadSubBg3Map(const void *src, int offset, u32 size);
extern void Vram_LoadSubBg3Tiles(void *src, int offset, u32 size);
extern u32 disableBankForX_(u16 *held);

#endif /* GAME_VRAM_BANKS_H_ */
