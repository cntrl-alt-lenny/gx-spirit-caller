#include "../game/match_record.h"

void func_0204f958(void) {
    int count = -1;
    int i;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & func_0204987c()->unk2e8) {
            count++;
        }
    }
    if (count == -1) {
        func_0204987c()->unke = 0;
    } else {
        func_0204987c()->unke = count;
    }
}
