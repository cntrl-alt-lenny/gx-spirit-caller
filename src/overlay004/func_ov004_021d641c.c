#include "game/ov004_core.h"

extern int func_02052cdc(void *a, void *b);


int func_ov004_021d641c(void) {
    int i;
    Ov004Record *p = data_ov004_0220b500.records;
    Ov004Scene *base = &data_ov004_0220b500;
    for (i = 0; i < 60; i++, p++) {
        if (func_02052cdc(&base->opponent, p)) {
            return i;
        }
    }
    return -1;
}
