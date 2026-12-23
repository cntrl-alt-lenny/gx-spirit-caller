#include "../game/ov002_duel.h"

extern void func_ov002_02253370(int a, int b, int c);

void func_ov002_02249d9c(int arg0)
{
    int i;
    int p = 1 - arg0;

    for (i = 0; i < 3; i++) {
        func_ov002_02253370(p, 11, data_ov002_022cf08c.requestValues[i + 1]);
    }
}
