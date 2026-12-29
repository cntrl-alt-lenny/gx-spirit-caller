#include "../game/ov003_core.h"

#define TEXT_TITLES 0x76c           /* + 1 to 44 */

/* 0 for a duelist, who has none. This looks at gSharedState_DuelistIds[side], not at the entry of
 * SIDE_INDEX(side) as the other functions do. */
char *Ov003_GetPlayerTitle(Janken *janken, int side) {
    int looks;

    if (gSharedState_DuelistIds[side] != 0) {
        return 0;
    }
    Text_SetWidthModeForLanguage(gSave.language);
    if (side != SIDE_PLAYER) {
        looks = gSharedState.opponentLooks;
    } else {
        looks = gSave.looks;
    }
    return GameText_Get(((looks & LOOKS_TITLE) >> LOOKS_TITLE_SHIFT) + TEXT_TITLES);
}
