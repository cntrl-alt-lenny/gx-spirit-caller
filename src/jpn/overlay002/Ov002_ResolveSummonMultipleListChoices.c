#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveSummonMultipleListChoices(Ov002Effect *effect, Ov002Effect *previous) {
    int side = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int freeZones;
        if (Ov002_CanActivateSpecialSummonFromList(effect, previous) == 0) {
            return 0;
        }
        freeZones = Ov002_CountFreeMonsterZones(side);
        if (freeZones < Ov002_ListCards(side, effect->id, 0)) {
            effect->targets[1] = Ov002_CountFreeMonsterZones(side);
        } else {
            effect->targets[1] = Ov002_ListCards(side, effect->id, 0);
        }
        if (effect->targets[1] == 0) {
            return 0;
        }
        Ov002_ShowPrompt(side, MSG_SUMMON_MONSTERS);
        return 0x7e;
    }
    case 0x7e:
        /* Modes above LIST_CHOOSE_ONE encode the selection limit as an offset, capped here at 32. */
        Ov002_OpenCardList(side, (effect->targets[1] < 0x20 ? effect->targets[1] : 0x20) +
                LIST_CHOOSE_ONE,
                effect->id, 0);
        effect->targets[0] = 0;
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        if (effect->targets[0] < effect->targets[1]) {
            Ov002CardWord *card = Ov002_GetListCardByOrder(effect->targets[0] + 1);
            Ov002_StartSpecialSummonAskPosition(side, card, 1, effect->id << 16);
            effect->targets[0]++;
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    default:
        return 0;
    }
}
