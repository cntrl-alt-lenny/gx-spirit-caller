#include "game/ov003_core.h"

char *Ov003_GetPlayerName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    func_02001d68(data_02104c78[index]);
    return data_02104c7a[index];
}
