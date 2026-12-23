#pragma thumb on
#include "ov004_aoss.h"
/* The network to join: "ESSID-AOSS", with the key "MELCO". */
int func_ov004_021dd27c(AossJoin *join) {
    join->nameLength = func_ov004_021dbd08(data_ov004_0220a300);
    func_ov004_021dbe68(join->name, data_ov004_0220a300, join->nameLength);
    join->security = 1;
    join->keyLength = func_ov004_021dbd08(data_ov004_0220a2f8);
    if (join->keyLength > 13) return -1;
    func_ov004_021dbe68(join->key, data_ov004_0220a2f8, join->keyLength);
    return 0;
}
