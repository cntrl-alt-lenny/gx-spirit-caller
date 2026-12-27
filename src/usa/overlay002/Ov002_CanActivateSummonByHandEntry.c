#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];
extern int Ov002_CanSpecialSummon(int);

int Ov002_CanActivateSummonByHandEntry(Ov002Effect *effect) {
    int player;
    unsigned int idx;
    unsigned int count;

    player = effect->player;
    if (((int (*)(int))Ov002_CanSpecialSummon)(player) == 0) {
        return 0;
    }
    player = effect->player;
    count = *(int *)(data_ov002_022cf098 + (player & 1) * (int)sizeof(Ov002Player));
    idx = 0;
    if (count > idx) {
        do {
            if (Ov002_CountListableCards(player, effect->id, idx) != 0) {
                return 1;
            }
            idx++;
            player = effect->player;
        } while (idx < *(unsigned int *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) +
                0xc));
    }
    return 0;
}
