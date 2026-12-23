#include "../game/ov002_selection.h"

extern int func_ov002_02270ab0(int a, int b, int c);

int func_ov002_0226d694(int a, int b) {
    int i;
    int j;
    int k = 0;
    Ov002Selection *d = &data_ov002_022cd220;

    d->player = a;
    d->card = b;
    d->flag1 = 1;
    d->count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (func_ov002_02270ab0(i, j, k) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
