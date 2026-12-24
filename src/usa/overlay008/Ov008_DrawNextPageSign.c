#include "../game/ov008_core.h"

typedef struct {
    int pictures[20];
} NextPageFrames;

#define SIGN_COLUMNS 5
#define SIGN_ROWS 3

/* The moving sign at the bottom right of the upper screen for a text that goes on. */
void Ov008_DrawNextPageSign(int shown) {
    NextPageFrames frames = *(const NextPageFrames *)gOv008_NextPageFrames;
    int picture;
    u16 *map;
    int row, column;

    picture = frames.pictures[(u32)(gOv008_InfoPointer->frame / 4) % 20];
    map = G2_GetBG1ScrPtr() + MAP_AT(27, 19);
    if (shown == 0 || picture < 0) {
        for (row = 0; row < SIGN_ROWS; row++) {
            for (column = 0; column < SIGN_COLUMNS; column++) {
                *map++ = 0;
            }
            map += MAP_COLUMNS - SIGN_COLUMNS;
        }
    } else {
        /* From here on `shown` is the next tile; another variable does not match. */
        shown = picture * (SIGN_COLUMNS * SIGN_ROWS) + SIGN_TILE_OFFSET / TILE_SIZE;
        for (row = 0; row < SIGN_ROWS; row++) {
            for (column = 0; column < SIGN_COLUMNS; column++) {
                *map++ = shown++ | MAP_PALETTE(4);
            }
            map += MAP_COLUMNS - SIGN_COLUMNS;
        }
    }
}
