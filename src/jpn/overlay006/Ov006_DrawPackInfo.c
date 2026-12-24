#include "../game/ov006_tables.h"

#define SIGN_TILE (FIRST_SIGN_TILE + MAP_PALETTE(3))
enum { SIGN_COLUMN = 27, SIGN_ROW = 19, SIGN_WIDTH = 5, SIGN_HEIGHT = 3, FIRST_SIGN_TILE = 522 };

typedef struct {
    u16 before[MAP_AT(SIGN_COLUMN, SIGN_ROW)];
    u16 places[SIGN_HEIGHT][MAP_COLUMNS];
} SignMap;

/* The moving sign for more text, in the corner of the screen. */
int Ov006_DrawPackInfo(PackInfo *info) {
    PageSignFrames table = gOv006_PageSignFrames;
    int frame = table.frames[(u32)(info->frame / 4) % 20];
    int x;
    int y;

    if (Ov006_HasMorePackText(info) && frame >= 0) {
        int tile = frame * (SIGN_WIDTH * SIGN_HEIGHT) + FIRST_SIGN_TILE;

        for (y = 0; y < SIGN_HEIGHT; y++) {
            for (x = 0; x < SIGN_WIDTH; x++) {
                ((SignMap *)G2_GetBG2ScrPtr())->places[y][x] =
                    (x + tile) | MAP_PALETTE(3);
            }
            tile += SIGN_WIDTH;
        }
    } else {
        for (y = 0; y < SIGN_HEIGHT; y++) {
            for (x = 0; x < SIGN_WIDTH; x++) {
                ((SignMap *)G2_GetBG2ScrPtr())->places[y][x] = MAP_PALETTE(3);
            }
        }
    }
    return 1;
}
