#include "../game/ov002_duel.h"

extern int func_ov002_02257564(int a, int b, int c);
extern void func_ov002_021d90f0(int a, int b, int c);

int func_ov002_02227bf8(int a) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (func_ov002_02257564(a, k, j) != 0) {
                func_ov002_021d90f0(k, j, 1);
            }
        }
    }
    return 0;
}
