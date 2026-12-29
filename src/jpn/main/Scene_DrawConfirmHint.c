#include "../game/scene.h"
#include "../game/data_strings.h"

#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/scene2d.h"

/* The hint is 8 tiles wide and 2 high, near the lower right corner of BG1. */
#define HINT_COLUMN 24
#define HINT_ROW 22
#define HINT_WIDTH (8 * TILE_SIZE)

/* Lets the hint blink: 16 frames on, 16 frames off. */
int Scene_DrawConfirmHint(void) {
    if (gSharedState.frame & 16) {
        void *tiles = G2_GetBG1CharPtr();
        Text_Draw(&gTextState, gConfirmHintText, tiles, HINT_COLUMN * 8, HINT_ROW * 8, 10);
    } else {
        Fill32(0, (char *)G2_GetBG1CharPtr() + MAP_AT(HINT_COLUMN, HINT_ROW) * TILE_SIZE,
            HINT_WIDTH);
        Fill32(0, (char *)G2_GetBG1CharPtr() + MAP_AT(HINT_COLUMN, HINT_ROW + 1) * TILE_SIZE,
            HINT_WIDTH);
    }
    return 1;
}
