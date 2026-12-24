/* func_ov002_0228867c: for a=0..4, guard Ov002_EffectFitsSlot(self,bit0,a)!=0;
 * on success read the card id of the player's slot a and
 * tail-check Ov002_CountListableCards(bit0,f0,id)!=0 -> return 1. Else return 0. */
#include "../game/ov002_duel.h"

struct S0228878cF2 { u16 bit0 : 1; u16 pad : 15; };
struct S0228878cSelf { u16 f0; struct S0228878cF2 f2; };

extern int Ov002_EffectFitsSlot(void *self, int bit0, int a);
extern int Ov002_CountListableCards(int bit0, unsigned short f0, int id);

int func_ov002_0228867c(struct S0228878cSelf *self) {
    int a;
    a = 0;
    for (; a < 5; a++) {
        if (Ov002_EffectFitsSlot(self, self->f2.bit0, a) != 0) {
            if (Ov002_CountListableCards(self->f2.bit0, self->f0, data_ov002_022cf08c.players[self->f2.bit0 & 1].slots[a].card.id) != 0)
                return 1;
        }
    }
    return 0;
}
