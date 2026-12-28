#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_GoesToGraveByOwnerAndKind(int player, int kind);

/* Needs a card in the Deck. Except for the Spell/Trap table event, a player with another card in hand
 * or any card on the field must also pass one general test for monsters going to the Graveyard. */
int Ov002_CanActivateReversalQuiz(Ov002Effect *effect) {
    int player = effect->player & 1;
    if (*(u32 *)(gOv002_Duel_DeckCount + player * (int)sizeof(Ov002Player)) == 0)
        return 0;
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE)
        goto allowed;
    if (Ov002_CountHandExceptSource(effect, effect->player) == 0) {
        if (Ov002_CountFieldCardsIncludingBattle(effect->player) == 0)
            goto allowed;
    }
    if (Ov002_GoesToGraveByOwnerAndKind(effect->player, 1) == 0)
        return 0;
allowed:
    return 1;
}
