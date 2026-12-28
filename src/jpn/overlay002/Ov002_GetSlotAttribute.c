extern int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);

int Ov002_GetSlotAttribute(int player, int slot) {
    return Ov002_GetSlotAttributeWithPriority(player, slot, 0x0);
}
