#include "../game/ov002_duel.h"

extern int Card_GetType(int id);
extern int Card_GetIcon(int id);
extern int Ov002_IsTrapMonster(int player, int idx);

int Ov002_FitsSlotSpellPurification(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0)
            return 0;
    }
    if (Card_GetType(id) != 0x16)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (Card_GetIcon(id) != 4)
        return 0;
    return ((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 9) & 1) == 0;
}
