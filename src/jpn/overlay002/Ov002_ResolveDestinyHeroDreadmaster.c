#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_slot.h"

/* After destruction, offer up to two summons. The first two targets track progress and count. */
int Ov002_ResolveDestinyHeroDreadmaster(Ov002Effect *effect) {
    int limit;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_DestroySlots(effect, Ov002_GetSlotMaskWhere(effect,
                Ov002_FitsSlotOwnLevelSumOrGroupExclusion));
        return 0x7f;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (Ov002_CountActiveCards(NECROVALLEY) == 0 || Ov002_CountActiveCardsOf(effect->player,
                0x158b, -1) != 0) {
            Ov002_AskYesNo(MSG_ASK_SPECIAL_SUMMON);
            return 0x7e;
        }
        return 0;
    case 0x7e:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        limit = Ov002_CountFreeMonsterZones(effect->player);
        if (limit >= 2) {
            limit = 2;
        }
        if (limit >= 0x20) {
            limit = 0x20;
        }
        Ov002_OpenCardList(effect->player, limit + LIST_ADJUSTED_BASE, effect->id, 0);
        return 0x7d;
    case 0x7d:
        effect->targets[0] = 0;
        effect->targets[1] = DUEL.dialogResult;
        Ov002_BeginEventGroup();
        return 0x7c;
    case 0x7c:
        if (effect->targets[0] < effect->targets[1]) {
            Ov002CardWord *card = Ov002_GetListCardByOrder(effect->targets[0] + 1);
            Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
            effect->targets[0]++;
            return 0x7c;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
