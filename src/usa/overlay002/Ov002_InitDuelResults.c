#include "game/ov002_result_digit.h"
#include "../game/ov002_strings.h"
#include "../game/ov002_zero_digits.h"
#include "../game/scene2d.h"
#include "../game/ov002_rewards.h"
#include "../game/card_text.h"

enum { LINK_WIFI = 2 };
enum { TEXT_HEADING = 0x835 };

/* Load the pictures and colours of the result list, and draw its digits and labels as sprites. */
void Ov002_InitDuelResults(Ov002Rewards *rewards) {
    GraphicsLoadRequest load;
    u16 palette[16];
    char *tiles;
    char *digitTiles;
    int i;
    int usesWifiLevel;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_ResultFontPath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xf980;
    load.paletteOffset = 10 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_ResultScrollPath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x10300;
    load.paletteOffset = 11 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    MIi_CpuCopyFast(gTextPalette, DB_OBJ_PALETTE(7), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(8), PALETTE_SIZE);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(1), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x27e0, 0);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(9), PALETTE_SIZE);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(2), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0, 0x3ff);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(3), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0, 0x27e0);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(4), PALETTE_SIZE);

    tiles = (char *)SUB_OBJ_TILES;
    digitTiles = tiles + 0x10900;
    MIi_CpuClearFast(0, digitTiles, 0x500);
    Text_SetWidthModeForLanguage(LANGUAGE_JAPANESE);
    {
        Ov002ResultDigit digit;
        Ov002ResultDigit zero;

        i = 0;
        zero = ((const Ov002ResultDigit *)gOv002_ResultZeroDigits)[1];
        for (; i < 10; i++) {
            digit = zero;
            digit.codes[1] += i;
            Text_InitArea(&gTextState, 2, 2);
            Text_DrawWithOutline(&gTextState, (char *)&digit, digitTiles + i * 0x80, 1, 2, 12);
        }
    }

    Text_LoadHalfWidthFonts(0x26);
    Text_SetWidthModeForLanguage(gSave.language);
    Ov002_DrawResultLabelTiles(GameText_Get(TEXT_HEADING), 0x10500, 12);
    rewards->headingWidth = Text_GetWidth(GameText_Get(TEXT_HEADING), 12);
    if (Link_GetKind() == LINK_WIFI && gSharedState.opponentFriend < 0) {
        usesWifiLevel = 1;
    } else {
        usesWifiLevel = 0;
    }
    Ov002_DrawResultLabelTiles(GameText_Get(usesWifiLevel + 0x6c6), 0x10e00, 10);
    if ((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) {
        Ov002_DrawResultLabelTiles(GameText_Get(0x8b6), 0x11600, 10);
    }
    Ov002_DrawResultLabelTiles(GameText_Get(0x836), 0x11200, 12);
}
