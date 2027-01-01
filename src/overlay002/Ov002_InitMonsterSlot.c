/* Ov002_InitMonsterSlot: put a card into an empty slot. */
#include "game/ov002_duel.h"
#include "game/ov002_slot_stats.h"

void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value, int active)
{
    Ov002Slot *entry = &gOv002_Duel.players[player & 1].slots[slot];
    Ov002_ClearDuelBytes(entry, sizeof(Ov002Slot));
    Ov002_CopyCardWord(&entry->card, card);
    entry->serial = ++gOv002_Duel.serial;
    entry->value = value;
    entry->active = active;
    gOv002_Duel.records[card->index * 2 + card->player].count++;
    gOv002_Duel.players[player & 1].slots[slot].flags |= SLOT_POSITION_CHANGE_BLOCKED;
    Ov002_WriteSlotFlag(player, slot, SLOT_WAS_FACE_UP_BIT, active);
    Ov002_WriteSlotFlag(player, slot, SLOT_NOT_OWNER_BIT, player != card->player);
}
