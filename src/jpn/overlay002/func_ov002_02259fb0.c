/* func_ov002_02259fb0: accept on either Ov002_SlotHasEffect or 021b3fb8 pending query. */
extern int Ov002_SlotHasEffect(int player, int kind, int code);
extern int func_ov002_021b3fb8(int player, int kind, int code);

int func_ov002_02259fb0(int player) {
    if (Ov002_SlotHasEffect(player, 0xB, 0x16A1) != 0)
        return 1;
    if (func_ov002_021b3fb8(player, 0xB, 0x1502) != 0)
        return 1;
    return 0;
}
