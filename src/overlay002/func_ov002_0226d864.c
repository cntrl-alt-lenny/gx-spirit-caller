#include "game/ov002_selection.h"

extern int func_ov002_0226d814(int id);
extern int func_ov002_022707b8(int player, int a, int b);
extern int func_ov002_021bc288(int player, int slot);
extern int func_ov002_021bc618(int arg0);
int func_ov002_0226d864(int a, int b) {
    int i;
    int j;
    int flag = 0;
    int count = func_ov002_0226d814(b);
    int k = 0;
    Ov002Selection *d = &data_ov002_022cd300;
    d->player = a;
    d->card = b;
    d->flag1 = 1;
    d->count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (func_ov002_022707b8(i, j, k) != 0) {
                if (i == a && j <= 4) {
                    if (func_ov002_021bc288(i, j) != 0) flag = 1;
                }
                count--;
            }
        }
    }
    if (count > 0) return 0;
    if (flag == 0) {
        if (func_ov002_021bc618(a) == 0) return 0;
    }
    return 1;
}
