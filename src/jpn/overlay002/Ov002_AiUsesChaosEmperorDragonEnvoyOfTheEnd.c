#include "../game/ov002_duel.h"

typedef struct {
    unsigned short pad;
    unsigned short side : 1;
} Obj;

extern int Ov002_CountFieldCardsIncludingBattle(int a);

int Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd(Obj *arg0) {
    int idx;
    int sum;
    int a = Ov002_CountFieldCardsIncludingBattle(0);
    sum = Ov002_CountFieldCardsIncludingBattle(1);
    idx = (1 - arg0->side) & 1;
    sum = a + sum + data_ov002_022cf08c.players[0].handCount + data_ov002_022cf08c.players[1].handCount;
    return data_ov002_022cf08c.players[idx].lifePoints <= sum * 300;
}
