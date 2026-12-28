#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Discards the whole hand, then returns as many chosen cards from the Graveyard. Nothing comes
 * back if fewer cards can be listed than the hand held. */
int Ov002_ResolveBeckoningLight(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int count = DUEL.players[effect->player & 1].handCount;
        EFFECTS.targetIndex = count;
        return count != 0 ? 0x7f : 0;
    }
    case 0x7f: {
        int count = DUEL.players[effect->player & 1].handCount;
        if (count == 0) {
            return 0x7e;
        }
        Ov002_DiscardHandCard(effect->player, 0, 0);
        return 0x7f;
    }
    case 0x7e: {
        int wanted = EFFECTS.targetIndex;
        int listed = Ov002_CountListableCards(effect->player, effect->id, 0);
        int count;
        if (listed < wanted) {
            return 0;
        }
        count = wanted;
        if (count >= 32) {
            count = 32;
        }
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE + count, effect->id, 0);
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7d;
    }
    case 0x7d: {
        unsigned int order = EFFECTS.targetIndex;
        unsigned int chosen = DUEL.dialogResult;
        if (order < chosen) {
            Ov002CardWord *card = Ov002_GetListCardByOrder(order + 1);
            Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, card);
            EFFECTS.targetIndex++;
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    default:
        return 0;
    }
}
