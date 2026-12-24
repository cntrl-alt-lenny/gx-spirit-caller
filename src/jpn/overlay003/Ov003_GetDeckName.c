#include "../game/ov003_core.h"

char *Ov003_GetDeckName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    Text_SetLanguage(data_02104bce[index]);
    return data_02104bd0[index];
}
