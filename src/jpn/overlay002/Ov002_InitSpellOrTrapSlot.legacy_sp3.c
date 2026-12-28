#include "../game/ov002_field.h"

extern void Ov002_ClearDuelBytes(void *dst, int size);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_WriteSlotFlag(int player, int slot, int flag, int value);

/* Puts a card into an empty Spell or Trap slot. Slot flags: 0, the controller is not the owner;
 * 20, SLOT_SET_THIS_TURN; 8, the card has been face up. */
void Ov002_InitSpellOrTrapSlot(int player, int slot, const Ov002CardWord *card, int faceUp) {
    Ov002Slot *entry = &SLOT(player, slot);
    Ov002CardRecord *record;
    int copy;
    u16 bits;
    u16 count;

    Ov002_ClearDuelBytes(entry, sizeof(Ov002Slot));
    Ov002_CopyCardWord(&entry->card, card);
    entry->serial = ++DUEL.serial;
    entry->value = 0;
    entry->faceUp = faceUp;
    copy = card->player;
    copy = (card->index << 1) + copy;
    record = &DUEL.records[copy];
    /* record->count++, in the form that gives the original instructions. */
    bits = *(u16 *)record;
    count = ((u32)bits << 17 >> 30) + 1;
    *(u16 *)record = (bits & ~0x6000) | ((u32)count << 30 >> 17);
    entry->counter = 0;
    Ov002_WriteSlotFlag(player, slot, 0, player != card->player);
    Ov002_WriteSlotFlag(player, slot, 20, faceUp == 0);
    Ov002_WriteSlotFlag(player, slot, 8, faceUp);
}
