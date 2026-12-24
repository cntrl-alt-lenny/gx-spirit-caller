/* func_ov002_0228de58: the slot's value from Ov002_GetSlotLevel, 0 when
 * Ov002_CountListableCards refuses it, 0x64 when func_ov002_0228dc90 accepts the slot. */

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int id, int amount);
extern int func_ov002_0228dc90(int player, int slot);

int func_ov002_0228de58(int player, int slot) {
    int r = Ov002_GetSlotLevel(player, slot);
    if (Ov002_CountListableCards(player, 0x1a98, r)) {
        if (func_ov002_0228dc90(player, slot))
            return 0x64;
        return r;
    }
    return 0;
}
