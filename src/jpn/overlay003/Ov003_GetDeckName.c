#include "../game/ov003_core.h"

char *Ov003_GetDeckName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    Text_SetWidthModeForLanguage(gSharedState_DeckLanguages[index]);
    return gSharedState_DeckNames[index];
}
