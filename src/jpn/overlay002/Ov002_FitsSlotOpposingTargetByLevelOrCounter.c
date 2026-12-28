#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountCounters1A90(int a, int b);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);

int Ov002_FitsSlotOpposingTargetByLevelOrCounter(Ov002Effect *effect, int player, int slot) {
    unsigned int i;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->id) {
    case DORA_OF_FATE:
        return Ov002_GetSlotLevel(player, slot) > 1;
    case A_RIVAL_APPEARS:
        effect->targets[2] = Ov002_GetSlotLevel(player, slot);
        i = 0;
        if (i < DUEL.players[effect->player & 1].handCount) {
            do {
                if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                    return 1;
                }
                i++;
            } while (i < DUEL.players[effect->player & 1].handCount);
        }
        return 0;
    case 0x1a9c:
        if (Ov002_CountCounters1A90(player, slot) == 0) {
            return 0;
        }
        return Ov002_CanChangeControl(player, slot, effect->id) != 0;
    }
    return 1;
}
