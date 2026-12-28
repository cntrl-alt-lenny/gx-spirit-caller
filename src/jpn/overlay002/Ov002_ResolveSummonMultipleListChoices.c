#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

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
