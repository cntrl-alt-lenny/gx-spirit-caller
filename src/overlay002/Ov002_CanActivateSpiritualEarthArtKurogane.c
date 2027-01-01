#include "game/ov002_effect.h"
#include "game/ov002_list_actions.h"
#include "game/ov002_summon_rules.h"

/* The player may Special Summon, and there is a card to list for the effect. */
int Ov002_CanActivateSpiritualEarthArtKurogane(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) != 0;
}
