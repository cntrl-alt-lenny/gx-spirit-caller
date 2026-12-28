#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; };

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
/* Declared with int parameters, as in Ov002_HasNoLightDarkOrWindMonsterFaceUp.c: the unsigned
 * parameters of its definition give this caller different code. */
extern int Ov002_GetSlotAttributeMask(int a, int b);
extern unsigned int Ov002_CountSetBits(unsigned int bits);
int Ov002_CanActivateElementalBurst(struct Self *self) {
    int player;
    int slot;
    int mask = 0;
    int count = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov002_CanTribute(self->player, player, slot)) {
                if (self->player == player || gOv002_Duel.players[player & 1].slots[slot].active != 0) {
                    int bits = Ov002_GetSlotAttributeMask(player, slot);
                    if ((int)Ov002_CountSetBits(bits) > 1) count++;
                    else mask |= bits;
                }
            }
        }
    }
    return count + (int)Ov002_CountSetBits(mask & 0x78) >= 4;
}
