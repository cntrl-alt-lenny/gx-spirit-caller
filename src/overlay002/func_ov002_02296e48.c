#include "game/ov002_duel.h"

typedef struct {
    unsigned short pad;
    unsigned short side : 1;
} Obj;

extern int func_ov002_021bbeac(int a);

int func_ov002_02296e48(Obj *arg0) {
    int idx;
    int sum;
    int a = func_ov002_021bbeac(0);
    sum = func_ov002_021bbeac(1);
    idx = (1 - arg0->side) & 1;
    sum = a + sum + data_ov002_022cf16c.players[0].handCount + data_ov002_022cf16c.players[1].handCount;
    return data_ov002_022cf16c.players[idx].lifePoints <= sum * 300;
}
