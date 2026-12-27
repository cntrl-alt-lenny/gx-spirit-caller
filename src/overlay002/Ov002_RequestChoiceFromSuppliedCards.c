#include "game/types.h"

extern void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count);

void Ov002_RequestChoiceFromSuppliedCards(int player, int effectId, const u16 *cards, int count) {
    u16 values[8];
    int i;
    values[0] = (u16)effectId;
    for (i = 0; i < count; i++) {
        values[i + 1] = cards[i];
    }
    Ov002_StartPlayerRequestWithValues(player, 0xf, values, count + 1);
}
