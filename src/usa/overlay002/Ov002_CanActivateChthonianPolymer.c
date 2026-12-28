#include "../game/ov002_summon.h"

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Card_IsFusion(int id);
extern int Card_AllowsFusionSummon(int a0);

int Ov002_CanActivateChthonianPolymer(Ov002Effect *effect) {
    int id;

    if (Ov002_CountTributableMonstersExcept(effect->player, -1) == 0) {
        return 0;
    }
    if (effect->event == EVENT_SPECIAL_SUMMON) {
        id = DUEL.records[effect->eventCopy].id;
        if (effect->eventPlayer != 1 - effect->player) {
            return 0;
        }
        if (Card_IsFusion(id) == 0) {
            return 0;
        }
        if (Card_AllowsFusionSummon(id) == 0) {
            return 0;
        }
        return effect->valueBit17 != 0;
    }
    return 0;
}
