#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummon(int a);

/* The card can be removed from its player's graveyard, and that player can Special Summon. With an
 * empty Deck there must also be a card to list. */
int Ov002_CanRemoveSelfForSummon(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (*(u32 *)(gOv002_Duel_DeckCount + PLAYER_OFFSET(effect->player)) == 0) {
        int filter = Ov002_GetCardListArgument(effect);

        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
