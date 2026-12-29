#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int graveIndex;
    Ov002CardWord *card;

    if (!Ov002_CountFreeMonsterZones(effect->player)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    graveIndex = Ov002_FindInGrave(effect->player, effect->copy);
    if (graveIndex >= 0) {
        if (Ov002_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex)) {
            card = &DUEL.players[effect->player & 1].grave[graveIndex];
            Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
        }
    }
    return 0;
}
