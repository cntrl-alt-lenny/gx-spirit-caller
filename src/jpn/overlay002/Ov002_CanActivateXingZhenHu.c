#include "../game/ov002_duel.h"
#include "ov002_core.h"

#include "../game/ov002_effect.h"

struct Ov002Effect;

struct Ov002Effect;
int Ov002_CanActivateXingZhenHu(struct Ov002Effect *self) {
    int counter = 0;
    for (int player = 0; player < 2; player++) {
        Ov002Slot *slot = gOv002_Duel.players[player & 1].slots;
        for (int idx = 0; idx <= 10; idx++) {
            if (Ov002_EffectFitsSlot(self, player, idx) != 0) {
                int copy = slot[idx].card.player + (slot[idx].card.index << 1);
                if (self->copy != copy) {
                    counter++;
                }
            }
        }
    }
    return counter >= 2;
}
