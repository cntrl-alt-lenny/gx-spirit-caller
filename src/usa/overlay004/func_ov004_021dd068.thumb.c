#pragma thumb on
#include "ov004_aoss.h"
/* The network to join: "ESSID-AOSS", with the key "MELCO". */
int func_ov004_021dd068(AossJoin *join) {
    join->nameLength = func_ov004_021dbaf4(data_ov004_0220a0a0);
    func_ov004_021dbc54(join->name, data_ov004_0220a0a0, join->nameLength);
    join->security = 1;
    join->keyLength = func_ov004_021dbaf4(data_ov004_0220a098);
    if (join->keyLength > 13) return -1;
    func_ov004_021dbc54(join->key, data_ov004_0220a098, join->keyLength);
    return 0;
}
