#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveSummonFusionChoice(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, Ov002_GetCardListArgument(effect)) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_FUSION_DECK);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id,
                Ov002_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        if (effect->id == CYBER_STEIN) {
            Ov002_StartSpecialSummon(effect->player, Ov002_GetChosenListCard(), 1, SUMMON_ATTACK,
                    0);
        } else {
            Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 0);
        }
        return 0;
    }
    return 0;
}
