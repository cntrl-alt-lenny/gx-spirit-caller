#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* The number destroyed limits the summon list. Store the limit in targets[1]. */
int Ov002_ResolveBigWaveSmallWave(Ov002Effect *effect) {
    int limit;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int mask = Ov002_GetFittingSlots(effect);
        limit = Ov002_CountSetBits(mask & Ov002_DestroySlots(effect, mask));
        if (limit == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        effect->targets[1] = limit;
        return 0x7f;
    }
    case 0x7f:
        limit = Ov002_ListCards(effect->player, effect->id, 0);
        if (limit >= Ov002_CountFreeMonsterZones(effect->player)) {
            limit = Ov002_CountFreeMonsterZones(effect->player);
        }
        if (limit != 0) {
            int count = effect->targets[1];
            if (count >= limit) {
                count = limit;
            }
            effect->targets[1] = count;
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNo(MSG_ASK_SPECIAL_SUMMON);
            }
            return 0x7e;
        }
        Ov002_ShowPrompt(effect->player, MSG_NO_SUMMON);
        return 0;
    case 0x7e:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_MONSTERS);
        return 0x7d;
    case 0x7d:
        Ov002_OpenCardList(effect->player, (effect->targets[1] >= 32 ? 32 : effect->targets[1]) +
                LIST_ADJUSTED_BASE, effect->id, 0);
        return 0x7c;
    case 0x7c:
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = DUEL.dialogResult;
        effect->targets[0] = 0;
        /* fall through */
    case 0x7b:
        if (effect->targets[0] < EFFECTS.targetIndex) {
            Ov002CardWord *card = Ov002_GetListCardByOrder(effect->targets[0] + 1);
            Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
            effect->targets[0]++;
            return 0x7b;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
