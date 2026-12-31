#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateElementalBurst(Ov002Effect *self) {
    int player;
    int slot;
    int mask = 0;
    int count = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov002_CanTribute(self->player, player, slot)) {
                if (self->player == player || gOv002_Duel.players[player & 1].slots[slot].active != 0) {
                    int bits = Ov002_GetSlotAttributeMask(player, slot);
                    if ((int)Ov002_CountSetBits(bits) > 1) {
                        count++;
                    } else {
                        mask |= bits;
                    }
                }
            }
        }
    }
    return count + (int)Ov002_CountSetBits(mask & 0x78) >= 4;
}
