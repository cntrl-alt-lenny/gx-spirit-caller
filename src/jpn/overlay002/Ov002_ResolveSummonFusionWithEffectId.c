#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveSummonFusionWithEffectId(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (effect->id == SUMMONER_OF_ILLUSIONS) {
            if (Ov002_CountTributableMonstersExcept(effect->player, (u16)((u8)effect->player |
                    ((u8)effect->slot << 8))) == 0) {
                return 0;
            }
            Ov002_RequestTributeChoice(effect->player, (u16)((u8)effect->player |
                    ((u8)effect->slot << 8)), 1);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_FUSION_DECK);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7d;
    case 0x7d: {
        Ov002CardWord *card = Ov002_GetChosenListCard();
        Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
        return 0;
    }
    }
    return 0;
}
