#include "../game/ov021_core.h"

/* Shows or hides the texts of the game, which are on BG3 of the main engine. */
int Ov021_ShowPairGame(PairGame *game, int shown) {
    game->shown = shown;
    {
        volatile u32 *display = &REG_DISPCNT;

        if (shown) {
            u32 planes = (*display & PLANES_MASK) >> 8;
            u32 rest = *display & ~PLANES_MASK;

            *display = rest | PLANES(planes | PLANE_BG3);
        } else {
            u32 planes = (*display & PLANES_MASK) >> 8;
            u32 rest = *display & ~PLANES_MASK;

            *display = rest | PLANES(planes & ~PLANE_BG3);
        }
        return 1;
    }
}
