#include "../game/ov002_card_info.h"
#include "../game/scene2d.h"
#include "../game/card_data.h"

#define NAME_COLUMNS 32
#define NAME_WIDTH 62                   /* tiles, in two rows */
#define NAME_HEIGHT 2
#define NAME_TILES_OFFSET 64            /* bytes: the text starts at tile 1 */

extern void Text_Draw8bppWithPalette(TextState *text, const char *string, char *tiles, int x, int y,
        int size);

/* Shows a card name, the high half of packedName giving its colour; 0 clears it. Calling again with
 * the same name scrolls a name that is too long for availableTiles. */
void Ov002_DrawCardInfoName(Ov002CardInfo *info, unsigned int packedName) {
    int row;
    unsigned short colour;
    char *base;
    unsigned short *dest;
    int y, x, tile;
    int offset, firstTile;

    /* Bit 1 of the layout moves the name to the bottom of the screen. */
    row = (int)gSave.duelLayout / 2 ? 22 : 0;
    if (packedName && packedName != info->name) {
        colour = (unsigned short)(packedName >> 16);
        info->name = packedName;
        packedName = (unsigned short)packedName;
        base = Vram_GetSubBg0TileBase();
        Text_InitArea(&gTextState, NAME_WIDTH, NAME_HEIGHT);
        MIi_CpuClearFast(0, base + NAME_TILES_OFFSET, 0x1f00);
        Text_SetOwnColours(&gTextState, 15 - colour, 0);
        Text_Draw8bppWithPalette(&gTextState, Card_GetName(packedName), base + NAME_TILES_OFFSET, 1,
                3, 12);
        dest = (unsigned short *)((char *)G2S_GetBG0ScrPtr() + row * 64);
        tile = 1;
        for (y = 0; y < NAME_HEIGHT; y++) {
            for (x = 0; x < NAME_COLUMNS; x++) {
                *dest++= tile++;
            }
            tile += NAME_WIDTH - NAME_COLUMNS;
        }
        info->nameTiles = (u32)(gTextState.x + 7) / 8;
        info->firstTile = 0;
        info->scrollTicks = 0;
    } else if (packedName) {
        unsigned short *dest;
        int y, x, tile;

        info->scrollTicks = (info->scrollTicks + 1) % (info->nameTiles * 8 + 96);
        offset = info->scrollTicks / 8 - info->availableTiles;
        firstTile = info->nameTiles - info->availableTiles;
        if (offset <= firstTile) {
            firstTile = offset;
        }
        if (firstTile <= 0) {
            firstTile = 0;
        }
        if (info->firstTile == firstTile) {
            return;
        }
        info->firstTile = firstTile;
        dest = (unsigned short *)((char *)G2S_GetBG0ScrPtr() + row * 64);
        tile = firstTile + 1;
        for (y = 0; y < NAME_HEIGHT; y++) {
            for (x = 0; x < NAME_COLUMNS; x++) {
                *dest++= tile++;
            }
            tile += NAME_WIDTH - NAME_COLUMNS;
        }
    } else {
        info->name = 0;
        MIi_CpuClearFast(0, (char *)G2S_GetBG0ScrPtr() + row * 64, 0x80);
    }
}
