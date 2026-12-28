#include "../game/ov002_ai.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiShouldTributeForHalfAttack(Ov002Effect *effect) {
    int i;
    int sum = 0;
    int value;

    for (i = 0; i <= FIELD_SLOT; i++) {
        if (DUEL.players[effect->player & 1].slots[i].card.id != 0) {
            sum += Ov002_GetSlotAttack(effect->player, i) / 2;
        }
    }
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= sum) {
        return 1;
    }
    value = Ov002_AiFindPreferredTribute(effect->player, 0);
    if (value >= 0) {
        if (Ov002_GetSlotAttack((unsigned char)value, (unsigned char)((u16)value >> 8)) >= 1000) {
            return 1;
        }
    }
    return 0;
}
