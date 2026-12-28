#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002Field4 {
    u16 : 6;
    u16 val : 9;
    u16 : 1;
};

struct Ov002Effect;
extern int Ov002_EffectFitsSlot(struct Ov002Effect *effect, int player, int slot);

struct Ov002Effect;
int Ov002_CanActivateXingZhenHu(struct Ov002Effect *self) {
    int counter = 0;
    for (int player = 0; player < 2; player++) {
        Ov002Slot *slot = gOv002_Duel.players[player & 1].slots;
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
