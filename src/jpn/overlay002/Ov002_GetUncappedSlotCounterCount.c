/* Ov002_GetUncappedSlotCounterCount: sibling of Ov002_GetSlotSpellCounterCount with the Card_HasUncappedCounters
 * gate. */
extern int gOv002_Duel_SlotCounter[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasUncappedCounters(int a);
int Ov002_GetUncappedSlotCounterCount(int player, int slot) {
    if (Card_HasUncappedCounters(Ov002_GetSlotCardId(player, slot)) == 0)
        return 0;
    return *(int *)((char *)gOv002_Duel_SlotCounter + (player & 1) * 0x868 + slot * 20);
}
