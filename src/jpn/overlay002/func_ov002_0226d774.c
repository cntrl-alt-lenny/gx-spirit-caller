#include "../game/ov002_selection.h"

extern int func_ov002_0226d724(int id);
extern int func_ov002_022706c8(int player, int a, int b);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int arg0);
int func_ov002_0226d774(int a, int b) {
    int i;
    int j;
    int flag = 0;
    int count = func_ov002_0226d724(b);
    int k = 0;
    Ov002Selection *d = &data_ov002_022cd220;
    d->player = a;
    d->card = b;
    d->flag1 = 1;
    d->count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (func_ov002_022706c8(i, j, k) != 0) {
                if (i == a && j <= 4) {
                    if (Ov002_IsZoneUsable(i, j) != 0) flag = 1;
                }
                count--;
            }
        }
    }
    if (count > 0) return 0;
    if (flag == 0) {
        if (Ov002_CountFreeMonsterZones(a) == 0) return 0;
    }
    return 1;
}
