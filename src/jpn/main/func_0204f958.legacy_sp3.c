#include "../game/match_record.h"

void func_0204f958(void) {
    int count = -1;
    int i;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & DwcMatch_GetWork()->unk2e8) {
            count++;
        }
    }
    if (count == -1) {
        DwcMatch_GetWork()->unke = 0;
    } else {
        DwcMatch_GetWork()->unke = count;
    }
}
