#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon.h"

int Ov002_ResolvePlaceTrapAsMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int mode = 1;
    unsigned int copy = effect->copy;
    Ov002Slot *p = &DUEL.players[effect->player & 1].slots[effect->slot];

    if (copy != COPY(p->card)) {
        return 0;
    }
    if (Ov002_CanActivateSummonTrapMonster(effect, previous) == 0) {
        return 0;
    }
    if (effect->id != EMBODIMENT_OF_APOPHIS) {
        if (effect->id == 0x1aca) {
            mode = 2;
        }
    } else {
        mode = 2;
    }
    Ov002_StartSpecialSummon(effect->player, &DUEL.players[effect->player & 1].slots[effect->slot].card,
            1,
            mode, 1);
    return 0;
}
