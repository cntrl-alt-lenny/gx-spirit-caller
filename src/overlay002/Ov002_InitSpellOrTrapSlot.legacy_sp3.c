#include "game/ov002_field.h"
#include "game/ov002_slot_stats.h"

/* Puts a card into an empty Spell or Trap slot. */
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
    Ov002_WriteSlotFlag(player, slot, SLOT_NOT_OWNER_BIT, player != card->player);
    Ov002_WriteSlotFlag(player, slot, SLOT_SET_THIS_TURN_BIT, faceUp == 0);
    Ov002_WriteSlotFlag(player, slot, SLOT_WAS_FACE_UP_BIT, faceUp);
}
