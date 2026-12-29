#include "../game/ov003_core.h"

char *Ov003_GetPlayerName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    Text_SetWidthModeForLanguage(gSharedState_NameLanguages[index]);
    return gSharedState_PlayerNames[index];
}
