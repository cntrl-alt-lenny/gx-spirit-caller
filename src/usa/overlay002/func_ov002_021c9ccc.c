/* func_ov002_021c9ccc: bail if Ov002_CountActiveCards(0x135D) fires, else report
 * Ov002_SlotHasEffect(player, 11, 0x1A1B) clear. */
extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int func_ov002_021c9ccc(int player) {
    if (Ov002_CountActiveCards(0x135D) != 0)
        return 0;
    return Ov002_SlotHasEffect(player, 0xB, 0x1A1B) == 0;
}
