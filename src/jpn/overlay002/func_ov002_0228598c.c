/* func_ov002_0228598c: take the listed cards off the field and put one token with their total in a free slot. */
#include "../game/ov002_duel.h"

extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_GetSlotBaseAttack(int side, int slot);
extern void func_ov002_0229cc4c(void *dst, int size);
int func_ov002_0228598c(int player, int id, u16 value, int count, u16 *pairs)
{
    int i;
    int sum = 0;
    int slot;
    for (i = 0; i < count; i++) {
        int pair = pairs[i];
        int side = pair & 0xff;
        int pos = (pair >> 8) & 0xff;
        sum += Ov002_GetSlotBaseAttack(side, pos);
        func_ov002_0229cc4c(&data_ov002_022cf08c.players[side & 1].slots[pos], sizeof(Ov002Slot));
    }
    slot = Ov002_FindFreeMonsterZone(player);
    if (slot < 0) return slot;
    data_ov002_022cf08c.players[player & 1].slots[slot].card.id = id;
    data_ov002_022cf08c.players[player & 1].slots[slot].active = 1;
    data_ov002_022cf08c.players[player & 1].slots[slot].value = value;
    if (id != 0x1388 && id != 0x1654) {
        if (id != 0x1688) return slot;
        sum *= 2;
    }
    data_ov002_022cf08c.players[player & 1].slots[slot].counter = sum;
    return slot;
}
