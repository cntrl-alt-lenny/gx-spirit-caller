#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int copy);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

/* Tests one hand card: a monster that would go to the grave and whose Level leaves a target on the
 * player's field. The Level is stored in targets[2] first, for the test of the slots. */
void Ov002_ListCardsForDoubleAttack(int player, int unusedEffectId, int handIndex) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[handIndex];
    int copy = COPY_AT(card);

    if (Card_IsMonster(card->id) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(copy) == 0) {
        return;
    }
    EFFECTS.effect->targets[2] = Ov002_GetHandCardLevel(player, copy);
    if (Ov002_CountFittingSlotsOf(EFFECTS.effect, player) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
