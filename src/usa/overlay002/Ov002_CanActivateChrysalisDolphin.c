#include "../game/ov002_effect_steps.h"
#include "game/ov002_extra_cards.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

/* Needs Neo Space, a tributable source card and a player who may Special Summon. With an empty Deck
 * there must also be a listable card. */
int Ov002_CanActivateChrysalisDolphin(Ov002Effect *effect) {
    int filter;

    if (Ov002_CountFaceUpCards(NEO_SPACE) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (*(u32 *)(gOv002_Duel_DeckCount + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
        filter = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
