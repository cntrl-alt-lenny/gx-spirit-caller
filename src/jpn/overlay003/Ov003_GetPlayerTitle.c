#include "../game/ov003_core.h"

#define TEXT_TITLES 0x76c           /* + 1 to 44 */

/* 0 for a duelist, who has none. This looks at data_02104b88[side], not at the entry of
 * SIDE_INDEX(side) as the other functions do. */
char *Ov003_GetPlayerTitle(Janken *janken, int side) {
    int looks;

    if (data_02104b88[side] != 0) {
        return 0;
    }
    func_02001d48(data_02104e6c.language);
    if (side != SIDE_PLAYER) {
        looks = data_02103fcc.opponentLooks;
    } else {
        looks = data_02104e6c.looks;
    }
    return func_0202c06c(((looks & LOOKS_TITLE) >> LOOKS_TITLE_SHIFT) + TEXT_TITLES);
}
