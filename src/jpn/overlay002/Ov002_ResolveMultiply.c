#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Fills the free monster zones with tokens, one at each call. */
int Ov002_ResolveMultiply(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, KURIBOH_TOKEN) == 0) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0x7e;
        }
        Ov002CardWord token = {0};
        token.id = KURIBOH_TOKEN;
        token.player = effect->player;
        Ov002_StartSpecialSummon(effect->player, &token, 1, 1, 1);
        return 0x7f;
    }
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
