#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanSpecialSummon(int);

int Ov002_CanActivateSummonFromListIfFlagClear(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    {
            int player = effect->player;
        int slot = effect->slot;
        unsigned int flags = *(unsigned int *)((char *)data_ov002_022cf0cc + (player & 1) *
                (int)sizeof(Ov002Player) +
                slot * 20);
        if ((flags >> 18) & 1) {
            return 0;
        }
        return Ov002_CountListableCards(player, effect->id, 0) > 0;
    }
}
