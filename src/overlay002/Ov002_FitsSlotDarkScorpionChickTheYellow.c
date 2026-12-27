/* Ov002_FitsSlotDarkScorpionChickTheYellow: card.id guard, require func_ov002_021c1ef0, then report
 * whether func_ov002_021c1e44 is clear (sibling of Ov002_FitsSlotMonsterTarget w/o the
 * idx guard). */
#include "game/ov002_duel.h"

extern int func_ov002_021c1ef0(void *card, int side, int slot);
extern int func_ov002_021c1e44(void *self, int player, int idx);
int Ov002_FitsSlotDarkScorpionChickTheYellow(void *self, int player, int idx) {
    Ov002Slot *sr = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    if (func_ov002_021c1ef0(self, player, idx) == 0)
        return 0;
    return func_ov002_021c1e44(self, player, idx) == 0;
}
