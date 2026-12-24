#pragma thumb on
#include "ov004_aoss.h"

/* The network to join: "ESSID-AOSS", with the key "MELCO". */
int Ov004_FillAossJoin(AossJoin *join) {
    join->nameLength = Ov004_AossStrlen(gOv004_AossNetworkName);
    Ov004_AossMemcpy(join->name, gOv004_AossNetworkName, join->nameLength);
    join->security = 1;
    join->keyLength = Ov004_AossStrlen(gOv004_AossMaker);
    if (join->keyLength > 13) {
        return -1;
    }
    Ov004_AossMemcpy(join->key, gOv004_AossMaker, join->keyLength);
    return 0;
}
