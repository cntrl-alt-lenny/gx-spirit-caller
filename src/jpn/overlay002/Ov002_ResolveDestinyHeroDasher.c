#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveDestinyHeroDasher(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        int handIndex = Ov002_FindInHand(effect->player, effect->targets[0]);
        if (handIndex >= 0) {
            Ov002_StartSpecialSummonAskPosition(effect->player,
                    &DUEL.players[effect->player & 1].hand[handIndex], 1, effect->id << 16);
        }
    }
    return 0;
}
