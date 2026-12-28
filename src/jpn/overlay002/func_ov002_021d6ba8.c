#include "../game/ov002_chain.h"

extern int Card_IsToken(int id);
extern int Ov002_CanTurnMonsterFaceDown(int player);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4);

/* Puts the monster face down in Defence Position. A Token, or a face-down monster, is only
 * turned to Defence Position. */
void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int idx) {
    int canFaceDown = Card_IsToken(DUEL.players[player & 1].slots[idx].card.id) == 0;

    if (Ov002_CanTurnMonsterFaceDown(effect->player) == 0) {
        return;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0) {
        return;
    }
    if (canFaceDown && DUEL.players[player & 1].slots[idx].active != 0) {
        if (DUEL.players[player & 1].slots[idx].value != 0) {
            Ov002_FlipCardByEffect(effect, player, idx, 0);
        } else {
            Ov002_TryChangePosition(effect, player, idx, 1, 0);
        }
    } else {
        if (DUEL.players[player & 1].slots[idx].value == 0) {
            Ov002_TryChangePosition(effect, player, idx, 0, 0);
        }
    }
}
