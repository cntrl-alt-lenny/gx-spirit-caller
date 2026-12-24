#include "../game/ov006_core.h"

#define WINDOW_MAP(popup) ((u16 (*)[WINDOW_MAP_COLUMNS])(popup)->windowMap)
#define WINDOW_TILE(popup, tile) \
    (((popup)->windowTile + (tile)) | MAP_PALETTE((popup)->windowPalette))
#define MAP_ROWS(map) ((u16 (*)[MAP_COLUMNS])(map))

/* The map of the file is a window with the parts for the first, the second and the third item of a
 * row or a column, and for the last one, which is another for an even number. An item is two and a
 * half tiles wide and high, so two together are five tiles. */
int Ov006_DrawPopupWindow(Popup *popup) {
    int y;
    int column;
    int row;
    long x;
    long firstX;
    int firstY;
    long lastX;
    int lastY;
    int outX;
    int outY;
    u16 tile;

    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE);
    *G2S_GetBG1ScrPtr() = popup->windowTile | MAP_PALETTE(popup->windowPalette);
    for (row = 0; row < popup->rows; row++) {
        if (row < popup->rows - 1) {
            if (row % 2 == 0) {
                firstY = 1;
                lastY = 3;
            } else {
                firstY = 4;
                lastY = 5;
            }
        } else {
            if (popup->rows % 2 != 0) {
                firstY = 6;
                lastY = 8;
            } else {
                firstY = 21;
                lastY = 23;
            }
        }
        for (column = 0; column < popup->columns; column++) {
            if (column < popup->columns - 1) {
                if (column % 2 == 0) {
                    firstX = 1;
                    lastX = 3;
                } else {
                    firstX = 4;
                    lastX = 5;
                }
            } else {
                if (popup->columns % 2 != 0) {
                    firstX = 6;
                    lastX = 8;
                } else {
                    firstX = 21;
                    lastX = 23;
                }
            }
            for (y = firstY; y <= lastY; y++) {
                /* As a `for` loop, or with x, firstX and lastX as int, it has other code. */
                x = firstX;
                if (x <= lastX) {
                    outY = (row * 5 + 1) / 2 + 1 + (y - firstY);
                    do {
                        tile = popup->windowMap[y * WINDOW_MAP_COLUMNS + x];
                        if (popup->columns == 1 && x == firstX) {
                            tile = WINDOW_MAP(popup)[y][1];
                        }
                        outX = (column * 5 + 1) / 2 + 1;
                        outX += x - firstX;
                        MAP_ROWS(G2S_GetBG1ScrPtr())[outY][outX] = WINDOW_TILE(popup, tile);
                        if (row == 0 && y == firstY) {
                            tile = popup->windowMap[x];
                            G2S_GetBG1ScrPtr()[outX] = WINDOW_TILE(popup, tile);
                        }
                        if (column == 0 && x == firstX) {
                            tile = WINDOW_MAP(popup)[y][0];
                            MAP_ROWS(G2S_GetBG1ScrPtr())[outY][0] = WINDOW_TILE(popup, tile);
                        }
                        x++;
                    } while (x <= lastX);
                }
            }
        }
    }
    return 1;
}
