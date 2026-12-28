#include "../game/ov002_chain.h"

extern int Ov002_IsZoneEmptyAndUsable(int player, int slot);

/* A free Spell and Trap zone of the opponent that is not among the choiceCount zones picked so far. */
int Ov002_FitsUnusedOpponentSpellZone(Ov002Effect *effect, int player, int slot) {
    int i, count;

    if (player == effect->player) {
        return 0;
    }
    if (slot < FIRST_BACK_ROW || slot >= FIELD_SLOT) {
        return 0;
    }
    if (Ov002_IsZoneEmptyAndUsable(player, slot) == 0) {
        return 0;
    }
    count = effect->choiceCount;
    for (i = 0; i < count; i++) {
        u16 location = (u8)player;

        location = location | ((u8)slot << 8);
        if (effect->targets[i] == location) {
            return 0;
        }
    }
    return 1;
}
