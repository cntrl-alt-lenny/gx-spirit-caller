#include "../game/ov005_local.h"

/* Three ways to load the fonts, one bit for each: to the given memory, to memory of their own, and
 * without the Japanese letters. */
extern void Text_LoadFontsTo(int mask, char *dst, int unused);
extern void Text_LoadFonts(int mask);
extern void Text_LoadSingleByteFonts(int mask);

/* The colours of the names in Ov005_LoadKeyboardGraphics and Ov005_DrawKeys. */
#define MAKE_PALETTE(n, to, from) \
    Palette_MakeGradient(colours, to, from); \
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(n), PALETTE_SIZE)

/* First step: sets up both screens and opens the keyboard. */
int Ov005_InitKeyboard(void) {
    u16 colours[16];

    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    REG_POWCNT1 |= LCD_SWAP;

    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_E);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_MAP(1) | BG_TILES(3);
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DISPCNT &= ~PLANES_MASK;
    GX_DispOn();

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_MAP(1) | BG_TILES(3);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(2) | BG_TILES(1);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(4) | BG_TILES(1);
    REG_DB_BG0CNT &= ~BGCNT_PRIORITY;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT |= DISPLAY_ON;

    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    Touch_Init();
    Text_SetLanguage(gSave.language);
    if (gSave.language == LANGUAGE_JAPANESE) {
        if (gOv005_KeyboardState.fontMemory) {
            Text_LoadFontsTo(4, gOv005_KeyboardState.fontMemory, gOv005_KeyboardState.fontMemorySize);
        } else {
            Text_LoadFonts(4);
        }
    } else {
        Text_LoadSingleByteFonts(12);
    }
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(0), PALETTE_SIZE);
    MAKE_PALETTE(2, 0, 0x7fff);
    MAKE_PALETTE(1, 0x3c00, 0x7fff);
    MAKE_PALETTE(4, 0x248b, 0x563f);
    MAKE_PALETTE(3, 0x248b, 0x7f3f);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    Ov005_OpenKeyboard(&gOv005_Keyboard);
    gOv005_KeyboardState.isTextEntered = 0;
    return 1;
}
