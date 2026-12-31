#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_summon_rules.h"

typedef unsigned short u16;
int Ov002_CanActivateConscription(Ov002Effect *self) {
    unsigned int v = gOv002_Duel.players[(1 - self->player) & 1].deckCount;
    if (v == 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(self->player) != 0;
}
