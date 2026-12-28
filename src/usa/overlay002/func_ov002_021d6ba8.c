#include "../game/ov002_chain.h"

extern int Card_IsToken(int id);
extern int Ov002_CanTurnMonsterFaceDown(int player);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot,
        int toggleFace, int minFlipKind);

/* Puts the monster face down in Defence Position. A Token, or a face-down monster, is only
 * turned to Defence Position. */
void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot) {
    int canFaceDown = Card_IsToken(DUEL.players[player & 1].slots[slot].card.id) == 0;

    if (Ov002_CanTurnMonsterFaceDown(effect->player) == 0) {
        return;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return;
    }
    if (canFaceDown && DUEL.players[player & 1].slots[slot].faceUp != 0) {
        if (DUEL.players[player & 1].slots[slot].battlePosition != 0) {
            Ov002_FlipCardByEffect(effect, player, slot, 0);
        } else {
            Ov002_TryChangePosition(effect, player, slot, 1, 0);
        }
    } else {
        if (DUEL.players[player & 1].slots[slot].battlePosition == 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
}
