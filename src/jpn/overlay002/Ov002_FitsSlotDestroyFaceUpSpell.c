#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1fa4(void *card, int side, int slot, int check);

int Ov002_FitsSlotDestroyFaceUpSpell(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (idx < 5 || idx > 10)
        return 0;
    if (((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 9) & 1) == 0) {
        if (Card_GetType(id) == 0x17)
            return 0;
    }
    if (func_ov002_021c1fa4(self, player, idx, 0) == 0)
        return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}
