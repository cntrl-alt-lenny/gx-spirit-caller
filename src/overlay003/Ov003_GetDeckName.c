#include "game/ov003_core.h"

char *Ov003_GetDeckName(Janken *janken, int side) {
    int index = SIDE_INDEX(side);

    func_02001d68(data_02104cae[index]);
    return data_02104cb0[index];
}
