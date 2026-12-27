extern int Ov002_CanTributeForSummon(int player, int owner, int slot);
extern int Ov002_CanTribute(int self, int player, int slot);

int Ov002_AiCanTributeSlot(int player, int owner, int slot, int forSummon) {
    if (forSummon != 0) {
        return Ov002_CanTributeForSummon(player, owner, slot);
    }
    return Ov002_CanTribute(player, owner, slot);
}
