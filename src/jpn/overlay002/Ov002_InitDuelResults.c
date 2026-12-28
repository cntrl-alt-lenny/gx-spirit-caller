#include "../game/scene2d.h"
#include "game/ov002_rewards.h"

enum { LINK_WIFI = 2 };
enum { TEXT_HEADING = 0x835 };

/* A full-width digit in Shift-JIS, two bytes and the end of the text. */
typedef struct {
    u8 lead, trail, end;
} Digit;

extern int Link_GetKind(void);
extern int Ov002_DrawResultLabelTiles(char *text, char *tileOffset, int size);
extern char data_ov002_022cc7b4[], data_ov002_022cc7d0[];
extern Digit gOv002_ResultZeroDigits[];

/* Load the pictures and colours of the result list, and draw its digits and labels as sprites. */
void Ov002_InitDuelResults(Ov002Rewards *rewards) {
    BackgroundLoad load;
    u16 palette[16];
    char *tiles;
    char *digitTiles;
    int i;
    int usesWifiLevel;

    GraphicsLoad_Init(&load);
    load.file = File_Load(data_ov002_022cc7b4, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xf980;
    load.paletteOffset = 10 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(data_ov002_022cc7d0, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x10300;
    load.paletteOffset = 11 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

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
    Text_SetLanguage(LANGUAGE_JAPANESE);
    {
        Digit digit;
        Digit zero;

        i = 0;
        zero = gOv002_ResultZeroDigits[1];
        for (; i < 10; i++) {
            digit = zero;
            digit.trail += i;
            Text_InitArea(&gTextState, 2, 2);
            Text_DrawWithOutline(&gTextState, (char *)&digit, digitTiles + i * 0x80, 1, 2, 12);
        }
    }

    Text_LoadHalfWidthFonts(0x26);
    Text_SetLanguage(gSave.language);
    Ov002_DrawResultLabelTiles(GameText_Get(TEXT_HEADING), (char *)0x10500, 12);
    rewards->headingWidth = Text_GetWidth(GameText_Get(TEXT_HEADING), 12);
    if (Link_GetKind() == LINK_WIFI && gSharedState.opponentFriend < 0) {
        usesWifiLevel = 1;
    } else {
        usesWifiLevel = 0;
    }
    Ov002_DrawResultLabelTiles(GameText_Get(usesWifiLevel + 0x6c6), (char *)0x10e00, 10);
    if ((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) {
        Ov002_DrawResultLabelTiles(GameText_Get(0x8b6), (char *)0x11600, 10);
    }
    Ov002_DrawResultLabelTiles(GameText_Get(0x836), (char *)0x11200, 12);
}
