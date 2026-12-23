#include "../game/ov004_core.h"

extern int DWC_IsEqualFriendData(void *a, void *b);


/* Looks up the opponent on screen. The callers pass that record, which is not used. */
int func_ov004_021d6330(Ov004Record *record) {
    int i;
    Ov004Record *p = data_ov004_0220b2a0.records;
    Ov004Scene *base = &data_ov004_0220b2a0;
    for (i = 0; i < 60; i++, p++) {
        if (DWC_IsEqualFriendData(&base->opponent, p)) {
            return i;
        }
    }
    return -1;
}
