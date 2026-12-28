#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_FindInDeck(int side, int copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_DestroyDeckCard(int player, int index, int opposing);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Special Summons from the Deck, up to one monster for each player effect with this card's id.
 * targets[0] is the number chosen. A chosen card with no free zone is destroyed. */
int Ov002_ResolveHumanWaveTactics(Ov002Effect *effect, Ov002Effect *context) {
    int count;
    Ov002CardWord *card;

    count = Ov002_CountSlotEffects(effect->player, PLAYER_EFFECTS, effect->id);
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 100;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_DECK);
            return 127;
        }
    case 127:
        count = count < 32 ? count : 32;
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE + count, effect->id, 0);
        return 126;
    case 126:
        EFFECTS.targetIndex = 0;
        count = DUEL.dialogResult;
        effect->targets[0] = count;
        Ov002_BeginEventGroup();
        return 125;
    case 125:
        if (EFFECTS.targetIndex < effect->targets[0]) {
            if (Ov002_CountFreeMonsterZones(effect->player) != 0) {
                card = Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1);
                Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
            } else {
                card = Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1);
                int deckIndex = Ov002_FindInDeck(effect->player,
                        Ov002_GetListCardByOrder(EFFECTS.targetIndex + 1)->index * 2 +
                                card->player);
                Ov002_DestroyDeckCard(effect->player, deckIndex, 0);
            }
            EFFECTS.targetIndex++;
            return 125;
        }
        Ov002_EndEventGroup();
        return effect->targets[0] < count ? 100 : 99;
    case 100:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 99;
    case 99:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
