#include "game/ov003_core.h"

#define TEXT_TITLES 0x76c           /* + 1 to 44 */

/* 0 for a duelist, who has none. This looks at data_02104c68[side], not at the entry of
 * SIDE_INDEX(side) as the other functions do. */
char *Ov003_GetPlayerTitle(Janken *janken, int side) {
    int looks;

    if (data_02104c68[side] != 0) {
        return 0;
    }
    func_02001d68(data_02104f4c.language);
    if (side != SIDE_PLAYER) {
        looks = data_021040ac.opponentLooks;
    } else {
        looks = data_02104f4c.looks;
    }
    return func_0202c0c0(((looks & LOOKS_TITLE) >> LOOKS_TITLE_SHIFT) + TEXT_TITLES);
}
