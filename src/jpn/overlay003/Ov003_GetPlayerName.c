#include "../game/ov003_core.h"

char *Ov003_GetPlayerName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    Text_SetLanguage(data_02104b98[index]);
    return data_02104b9a[index];
}
