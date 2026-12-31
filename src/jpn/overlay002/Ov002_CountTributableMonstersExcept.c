#include "game/ov002_effect_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

#include "ov002_core.h"

int Ov002_CountTributableMonstersExcept(int tributingPlayer, int excludeKey) {
    int player;
    int slot;
    int sum;
    char *p;

    sum = 0;
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return sum;
    }

    for (player = 0; player < 2; player++) {
        p = (char *)&gOv002_Duel + (player & 1) * 0x868 + 0x30;
        for (slot = 0; slot < 5; slot++, p += 20) {
            if (((Ov002CardWord *)p)->id == 0) {
                continue;
            }
            if (excludeKey == (u16)((u8)player | ((u8)slot << 8))) {
                continue;
            }
            sum += Ov002_CanTribute(tributingPlayer, player, slot);
        }
    }
    return sum;
}
