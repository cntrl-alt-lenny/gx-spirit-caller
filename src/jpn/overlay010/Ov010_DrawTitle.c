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
        text = func_0202c06c(TEXT_TUTORIAL);
        break;
    case TITLE_PUZZLE:
        text = func_0202c06c(TEXT_PUZZLE);
        break;
    case TITLE_MAIL:
        text = func_0202c06c(TEXT_MAIL);
        break;
    default:
        text = func_0202c06c(TEXT_TUTORIAL);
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
        textWidth = func_02005488(text, size);
        if (textWidth + 2 <= width * 8) {
            break;
        }
    }
    func_02001cec(&data_02102bb0, width, height);
    func_02001d48(data_02104e6c.language);
    func_02001c78(15, 1);
    func_0200506c(&data_02102bb0, text, tiles, (width * 8 - textWidth) >> 1,
        (height * 8 - size) >> 1, size);
    Ov010_WriteMap(layer, area, tile, palette);
    return 1;
}
