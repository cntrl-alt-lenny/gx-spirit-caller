/* func_ov002_0228de58: the slot's value from func_ov002_021c84e0, 0 when
 * func_ov002_022536e8 refuses it, 0x64 when func_ov002_0228dc90 accepts the slot. */

extern int func_ov002_021c84e0(int player, int slot);
extern int func_ov002_022536e8(int player, int id, int amount);
extern int func_ov002_0228dc90(int player, int slot);

int func_ov002_0228de58(int player, int slot) {
    int r = func_ov002_021c84e0(player, slot);
    if (func_ov002_022536e8(player, 0x1a98, r)) {
        if (func_ov002_0228dc90(player, slot))
            return 0x64;
        return r;
    }
    return 0;
}
