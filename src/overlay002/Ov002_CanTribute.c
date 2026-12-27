extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern char data_ov002_022cf1ac[];
extern char data_ov002_022cf1a4[];

int Ov002_CanTribute(int self, int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    if (id == 0) return 0;
    if (slot >= 5) return 0;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    if (self != player) {
        if (Ov002_SlotHasEffectValue(player, slot, 0x13eb, self) == 0) return 0;
    }
    if (Ov002_SlotHasEffect(player, slot, 0x16a4) != 0) return 0;
    if (Ov002_SlotHasEffect(player, slot, 0x12d1) != 0) return 0;
    if (id == 0x1900 || id == 0x1aad) {
        int off = (player & 1) * 0x868;
        unsigned int f = *(unsigned int *)(data_ov002_022cf1ac + off + slot * 20);
        unsigned short h = *(unsigned short *)(data_ov002_022cf1a4 + off + slot * 20);
        if ((h & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) return 0;
    }
    return 1;
}
