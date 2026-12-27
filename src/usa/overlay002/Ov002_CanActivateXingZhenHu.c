#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002Field4 {
    u16 : 6;
    u16 val : 9;
    u16 : 1;
};

extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);

int Ov002_CanActivateXingZhenHu(void *self) {
    int counter = 0;
    for (int player = 0; player < 2; player++) {
        Ov002Slot *slot = data_ov002_022cf08c.players[player & 1].slots;
        for (int idx = 0; idx <= 10; idx++) {
            if (Ov002_EffectFitsSlot(self, player, idx) != 0) {
                int computed = slot[idx].card.player + (slot[idx].card.index << 1);
                struct Ov002Field4 *f4 = (struct Ov002Field4 *)((char *)self + 4);
                if (f4->val != computed) {
                    counter++;
                }
            }
        }
    }
    return counter >= 2;
}
