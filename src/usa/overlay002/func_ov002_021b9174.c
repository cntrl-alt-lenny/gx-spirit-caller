/* func_ov002_021b9174: put a card into an empty slot. */
#include "../game/ov002_duel.h"

extern void *func_ov002_0229cc4c(void *dst, int size);
extern void func_ov002_021b90e4(Ov002CardWord *dst, const Ov002CardWord *src);
extern void func_ov002_021c9aa0(int player, int slot, int kind, int value);
void func_ov002_021b9174(int player, int slot, const Ov002CardWord *card, int value, int active)
{
    Ov002Slot *entry = &data_ov002_022cf08c.players[player & 1].slots[slot];
    func_ov002_0229cc4c(entry, sizeof(Ov002Slot));
    func_ov002_021b90e4(&entry->card, card);
    entry->serial = ++data_ov002_022cf08c.serial;
    entry->value = value;
    entry->active = active;
    data_ov002_022cf08c.records[card->index * 2 + card->player].count++;
    data_ov002_022cf08c.players[player & 1].slots[slot].flags |= 0x200000;
    func_ov002_021c9aa0(player, slot, 8, active);
    func_ov002_021c9aa0(player, slot, 0, player != card->player);
}
