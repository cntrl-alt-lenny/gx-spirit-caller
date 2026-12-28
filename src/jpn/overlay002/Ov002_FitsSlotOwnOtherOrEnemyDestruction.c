#include "../game/ov002_effect_steps.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);

/* With targets[2] clear: the player's own cards except the source. Once it is set (see
 * Ov002_ResolveDestroyAgainByGraveIncrease): opposing cards that can be destroyed. An active card
 * 0x1434 in a monster slot never fits. */
int Ov002_FitsSlotOwnOtherOrEnemyDestruction(Ov002Effect *effect, int player, int slot) {
    if (effect->targets[2] != 0) {
        if (DUEL.players[player & 1].slots[slot].card.id == 0) {
            return 0;
        }
        if (player == effect->player) {
            return 0;
        }
        if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
            return 0;
        }
        if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
            return 0;
        }
        if (slot <= LAST_MONSTER_SLOT) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1434) != 0) {
                return 0;
            }
        }
    } else {
        if (effect->player != player) {
            return 0;
        }
        if (DUEL.players[player & 1].slots[slot].card.id == 0) {
            return 0;
        }
        if (COPY(DUEL.players[player & 1].slots[slot].card) == effect->copy) {
            return 0;
        }
        if (slot <= LAST_MONSTER_SLOT) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1434) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
