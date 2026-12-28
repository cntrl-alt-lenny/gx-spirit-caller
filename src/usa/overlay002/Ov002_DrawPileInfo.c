#include "../game/ov002_board.h"
#include "game/ov002_card_info.h"
#include "../game/ov002_turn.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct TextState TextState;

enum { FIRST_PILE_TEXT = 0x246 };

extern TextState gTextState;
extern struct { int unk0; u32 : 3, mode : 2, : 27; } gSave;
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y,
        int size);
extern char *DialogText_Get(int index);
extern int Ov002_GetPileCount(int player, int area);

/* Show the text of a pile in place of a card name. Modes 2 and 3 use the two lowest rows of the screen.
 * The negative number in info->name says which pile, with how many cards, is on show. */
void Ov002_DrawPileInfo(Ov002CardInfo *info, Ov002BoardLocation *location) {
    int row;
    int pile;
    int opposing;
    int player, area;
    u16 shown;
    char *tiles;
    u16 *map;
    int y, x, tile;

    row = (int)gSave.mode / 2 ? 22 : 0;
    player = location->player;
    area = location->area;
    opposing = (DUEL_INFO.localPlayer ^ 1) == player;
    pile = opposing + (area - EXTRA_DECK) * 2;
    shown = (u8)(pile + 10) | ((u8)Ov002_GetPileCount(player, area) << 8);
    if (info->name == -shown) {
        return;
    }
    info->name = -shown;
    tiles = Vram_GetBankBaseCD();
    Text_InitArea(&gTextState, 62, 2);
    MIi_CpuClearFast(0, tiles + 64, 0x1f00);
    Text_Draw8bppWithPalette(&gTextState, DialogText_Get(pile + FIRST_PILE_TEXT), tiles + 64, 1, 3,
            12);
    map = (u16 *)((char *)G2S_GetBG0ScrPtr() + row * 64);
    tile = 1;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            *map++ = tile++;
        }
        tile += 30;
    }
    info->nameTiles = 0;
    info->firstTile = 0;
    info->scrollTicks = 0;
}
