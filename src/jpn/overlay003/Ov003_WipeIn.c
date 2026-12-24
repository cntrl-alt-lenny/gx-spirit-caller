#include "../game/ov003_core.h"

#define WIPE_FRAMES 64
#define SHADES 8                    /* tiles 2 (nothing) to 9 of chrfade_bt; 10 is black */
#define MAIN_ENTRY MAP_PALETTE(2)
#define FLIP_Y 0x800

/* A row of shades moves over each screen and leaves it open: down on the lower screen, up on the
 * upper one. Two frames for a row. */
int Ov003_WipeIn(Janken *janken) {
    u16 *map = G2_GetBG0ScrPtr();
    u16 *subMap = G2S_GetBG0ScrPtr();
    int shade, y, x;

    if (janken->timer == 0) {
        func_02036540(SOUND_GROUP(0), 32);
    }
    janken->timer += janken->timer < WIPE_FRAMES;
    for (y = 23; y >= 0; y--) {
        for (x = 0; x < MAP_COLUMNS; x++) {
            shade = (janken->timer >> 1) - (23 - y);
            if (shade > 0 && shade <= SHADES) {
                map[y * MAP_COLUMNS + x] = (10 - shade) | (MAIN_ENTRY | FLIP_Y);
            }
            if (shade > 0 && shade <= SHADES) {
                subMap[(23 - y) * MAP_COLUMNS + x] = (10 - shade) | MAIN_ENTRY;
            }
        }
    }
    if (janken->timer < WIPE_FRAMES) {
        return 0;
    }
    MIi_CpuClearFast(0, map, MAP_SIZE);
    MIi_CpuClearFast(0, subMap, MAP_SIZE);
    janken->timer = 0;
    return 1;
}
