#include "../game/ov002_duel.h"

struct Card { u32 id:13; u32 side:1; u32 rest:8; u32 index:8; u32 tail:2; };

extern void Ov002_ClearDuelBytes(void *dst, int size);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern void Ov002_WriteSlotFlag(int arg0, int arg1, int arg2, int arg3);

void Ov002_InitSpellOrTrapSlot(int player, int slot, struct Card *card, int value) {
    Ov002Slot *entry = &data_ov002_022cf08c.players[player & 1].slots[slot];
    Ov002CardRecord *counter;
    int key;
    u16 bits;
    u16 count;

    Ov002_ClearDuelBytes(entry, 20);
    Ov002_CopyCardWord((int *)&entry->card, (const int *)card);
    entry->serial = ++data_ov002_022cf08c.serial;
    entry->value = 0;
    entry->active = value;
    key = card->side;
    key = (card->index << 1) + key;
    counter = &data_ov002_022cf08c.records[key];
    bits = *(u16 *)counter;
    count = ((u32)bits << 17 >> 30) + 1;
    *(u16 *)counter = (bits & ~0x6000) | ((u32)count << 30 >> 17);
    entry->counter = 0;
    Ov002_WriteSlotFlag(player, slot, 0, player != card->side);
    Ov002_WriteSlotFlag(player, slot, 20, value == 0);
    Ov002_WriteSlotFlag(player, slot, 8, value);
}
