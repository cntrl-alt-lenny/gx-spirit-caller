/* func_ov002_0228dd48: the slot's value from func_ov002_021c8400, 0 when
 * func_ov002_02253600 refuses it, 0x64 when func_ov002_0228db80 accepts the slot. */

extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_02253600(int player, int id, int amount);
extern int func_ov002_0228db80(int player, int slot);

int func_ov002_0228dd48(int player, int slot) {
    int r = func_ov002_021c8400(player, slot);
    if (func_ov002_02253600(player, 0x1a98, r)) {
        if (func_ov002_0228db80(player, slot))
            return 0x64;
        return r;
    }
    return 0;
}
