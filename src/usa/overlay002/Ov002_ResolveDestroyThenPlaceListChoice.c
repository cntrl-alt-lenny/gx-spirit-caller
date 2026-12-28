#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_StartSpecialSummon(
        int player, Ov002CardWord *card, int faceUp, int position, unsigned int sourceAndFlags);

/* Summon the chosen monster on the opposing side after destroying the first target. */
int Ov002_ResolveDestroyThenPlaceListChoice(Ov002Effect *effect) {
    Ov002CardWord *card;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return Ov002_TryDestroyFirstTarget(effect) != 0 ? 0x7f : 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(1 - effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, 0xf0);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7d;
    case 0x7d:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 0;
        } else {
            card = Ov002_GetChosenListCard();
            Ov002_AskForCardPosition(0xf7, (Ov002_GetChosenListCard())->index * 2 + card->player,
                    1);
        }
        return 0x7c;
    case 0x7c:
        Ov002_StartSpecialSummon(1 - effect->player, Ov002_GetChosenListCard(), 1,
                DUEL.dialogResult, ((unsigned int)effect->id << 16) | OPPOSING_SIDE);
        break;
    }
    return 0;
}
