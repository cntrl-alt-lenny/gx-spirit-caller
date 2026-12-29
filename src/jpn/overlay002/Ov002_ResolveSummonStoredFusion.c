#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveSummonStoredFusion(Ov002Effect *effect) {
    int extraIndex;

    extraIndex = Ov002_FindInExtraDeckByName(effect->player, effect->targets[0]);

    if (((int (*)(int, int))Ov002_CanSpecialSummon)(effect->player,
            effect->locationFlags) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (extraIndex >= 0) {
        Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player &
                1].extra[extraIndex], 1,
                0);
    }
    return 0;
}
