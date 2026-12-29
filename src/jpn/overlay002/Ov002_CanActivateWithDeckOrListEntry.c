#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateWithDeckOrListEntry(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        int filter = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
