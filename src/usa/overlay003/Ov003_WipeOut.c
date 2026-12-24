#include "../game/ov003_core.h"

#define WIPE_FRAMES 64
#define SHADES 8                    /* tiles 2 (nothing) to 9 of chrfade_bt; 10 is black */
#define MAIN_ENTRY MAP_PALETTE(2)
#define FLIP_Y 0x800

/* The other way: both screens become black. */
int Ov003_WipeOut(Janken *janken) {
    u16 *map = G2_GetBG0ScrPtr();
    u16 *subMap = G2S_GetBG0ScrPtr();
    int y, x;

    janken->timer += janken->timer < WIPE_FRAMES;
    for (y = 23; y >= 0; y--) {
        for (x = 0; x < MAP_COLUMNS; x++) {
            int shade = (janken->timer >> 1) - (23 - y);

            if (shade > 0 && shade <= SHADES) {
                map[(23 - y) * MAP_COLUMNS + x] = (shade + 2) | (MAIN_ENTRY | FLIP_Y);
            }
            if (shade > 0 && shade <= SHADES) {
                subMap[y * MAP_COLUMNS + x] = (shade + 2) | MAIN_ENTRY;
            }
        }
    }
    if (janken->timer >= WIPE_FRAMES) {
        janken->timer = 0;
        return 1;
    }
    return 0;
}
