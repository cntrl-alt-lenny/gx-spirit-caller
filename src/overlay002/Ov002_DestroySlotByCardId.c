extern unsigned int Ov002_DestroySlotsByCardId(int a, int b, int c);

/* Destroys one slot through Ov002_DestroySlotsByCardId and tells whether it went. The destroying
 * card is cardId, on the slot's own side or, with opposing set, on the other one. */
int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId) {
    int bit = 1 << (slot + player * 16);
    return (Ov002_DestroySlotsByCardId(player ^ opposing, cardId, bit) & bit) != 0;
}
