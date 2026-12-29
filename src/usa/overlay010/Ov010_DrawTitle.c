#include "../game/ov010_core.h"

enum { TEXT_TUTORIAL = 0x28b, TEXT_PUZZLE = 0x28c, TEXT_MAIL = 0x700 };

/* Draws a title into the middle of an area, in the largest size that fits: 14, 12, 10 or 8 pixels.
 * Returns 0 when none does. */
int Ov010_DrawTitle(int title, int layer, const TileArea *area, int tile, int palette) {
    char *text;
    int width;
    int size;
    int textWidth;
    char *tiles;
    int height;

    tiles = (char *)Ov010_GetLayerTiles(layer) + tile * TILE_SIZE;
    width = area->width;
    height = area->height;
    size = 16;
    switch (title) {
    case TITLE_TUTORIAL:
        text = GameText_Get(TEXT_TUTORIAL);
        break;
    case TITLE_PUZZLE:
        text = GameText_Get(TEXT_PUZZLE);
        break;
    case TITLE_MAIL:
        text = GameText_Get(TEXT_MAIL);
        break;
    default:
        text = GameText_Get(TEXT_TUTORIAL);
        break;
    }
    for (;;) {
        switch (size) {
        default:
            size = 14;
            break;
        case 14:
            size = 12;
            break;
        case 12:
            size = 10;
            break;
        case 10:
            size = 8;
            break;
        case 8:
            return 0;
        }
        textWidth = Text_GetWidth(text, size);
        if (textWidth + 2 <= width * 8) {
            break;
        }
    }
    Text_InitArea(&gTextState, width, height);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetColours(15, 1);
    Text_DrawWithOutline(&gTextState, text, tiles, (width * 8 - textWidth) >> 1,
        (height * 8 - size) >> 1, size);
    Ov010_WriteMap(layer, area, tile, palette);
    return 1;
}
