/* Ov002_InitMonsterSlot: put a card into an empty slot. */
#include "../game/ov002_duel.h"

extern void Ov002_ClearDuelBytes(void *dst, int size);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_WriteSlotFlag(int player, int slot, int kind, int value);
void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value, int active)
{
    Ov002Slot *entry = &data_ov002_022cf08c.players[player & 1].slots[slot];
    Ov002_ClearDuelBytes(entry, sizeof(Ov002Slot));
    Ov002_CopyCardWord(&entry->card, card);
    entry->serial = ++data_ov002_022cf08c.serial;
    entry->value = value;
    entry->active = active;
    data_ov002_022cf08c.records[card->index * 2 + card->player].count++;
    data_ov002_022cf08c.players[player & 1].slots[slot].flags |= 0x200000;
    Ov002_WriteSlotFlag(player, slot, 8, active);
    Ov002_WriteSlotFlag(player, slot, 0, player != card->player);
}
