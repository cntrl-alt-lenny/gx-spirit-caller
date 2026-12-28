extern int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon) {
    if (forSummon != 0) {
        return Ov002_CanTributeForSummon(player, slotPlayer, slot);
    }
    return Ov002_CanTribute(player, slotPlayer, slot);
}
