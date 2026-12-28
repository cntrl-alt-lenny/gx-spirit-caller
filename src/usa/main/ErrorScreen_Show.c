#include "game/card_files.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "../game/scene2d.h"

#define DISPCNT_TILE_BASE 0x07000000    /* of DISPCNT: where all layers count their tiles from */
#define DISPCNT_MAP_BASE 0x38000000     /* and their maps */
#define TEXT_ERRORS 0x320               /* the game text of error 0 */
#define TEXT_PALETTE_SLOT 15

extern void Text_FreeFonts(void);
extern void VBlank_ClearCallback(void);
extern void Main_SetTransferPoll(int value);
extern int GX_DisableBankForLCDC(void);
extern void Text_LoadSingleByteFonts(int mask);

/* Resets both screens and writes the message of an error on BG1 of the main engine, which is on the
 * lower screen here. */
void ErrorScreen_Show(int error) {
    CardFiles cardData;
    u32 tiles;
    void *vram;
    char *text;

    Text_FreeFonts();
    Memory_FreeGroups();
    VBlank_ClearCallback();
    Main_SetTransferPoll(0);
    REG_POWCNT1 &= ~LCD_SWAP;
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_D);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetGraphicsMode(1, 0, 1);
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG1);
    REG_DISPCNT &= ~WINDOWS_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    REG_DISPCNT &= ~DISPCNT_TILE_BASE;
    REG_DISPCNT &= ~DISPCNT_MAP_BASE;
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_TILES(1);
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG1);
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_TILES(1);
    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Text_InitArea(&gTextState, 29, 24);
    Text_LoadSingleByteFonts(8);
    Text_SetLanguage(gSave.language);
    CardData_SetWork(&cardData);
    CardData_Load(gSave.language);
    GX_LoadBGPltt(gTextPalette, TEXT_PALETTE_SLOT * PALETTE_SIZE, PALETTE_SIZE);
    Text_WriteMap(&gTextState, G2_GetBG1ScrPtr(), 0, TEXT_PALETTE_SLOT);
    GXS_LoadBGPltt(gTextPalette, TEXT_PALETTE_SLOT * PALETTE_SIZE, PALETTE_SIZE);
    Text_WriteMap(&gTextState, G2S_GetBG1ScrPtr(), 0, TEXT_PALETTE_SLOT);
    /* The original adds zero to the tile address, held as a number. */
    tiles = 0;
    vram = G2_GetBG1CharPtr();
    text = GameText_Get(error + TEXT_ERRORS);
    tiles += (u32)vram;
    Text_Draw(&gTextState, text, (char *)tiles, 22, 75, 14);
    CardData_Free();
    Memory_FreeGroups();
}
