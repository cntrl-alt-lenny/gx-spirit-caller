#include "../game/display_load.h"
#include "../game/vram_banks.h"

/* Takes every VRAM bank from its use and switches it off. */
void GX_InitGXState(void) {
    gVramBankState[VRAM_USE_LCDC] = 0;
    gVramBankState[VRAM_USE_BG] = 0;
    gVramBankState[VRAM_USE_OBJ] = 0;
    gVramBankState[VRAM_USE_ARM7] = 0;
    gVramBankState[VRAM_USE_TEX] = 0;
    gVramBankState[VRAM_USE_TEX_PLTT] = 0;
    gVramBankState[VRAM_USE_CLEAR_IMAGE] = 0;
    gVramBankState[VRAM_USE_BG_EXT_PLTT] = 0;
    gVramBankState[VRAM_USE_OBJ_EXT_PLTT] = 0;
    gVramBankState[VRAM_USE_SUB_BG] = 0;
    gVramBankState[VRAM_USE_SUB_OBJ] = 0;
    gVramBankState[VRAM_USE_SUB_BG_EXT_PLTT] = 0;
    gVramBankState[VRAM_USE_SUB_OBJ_EXT_PLTT] = 0;
    REG_VRAMCNT_ABCD = 0;
    REG_VRAMCNT_E = 0;
    REG_VRAMCNT_F = 0;
    REG_VRAMCNT_G = 0;
    REG_VRAMCNT_HI = 0;
}
