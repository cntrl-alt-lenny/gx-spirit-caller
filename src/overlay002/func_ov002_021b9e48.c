/* func_ov002_021b9e48: sibling of func_ov002_021b9e00 with the func_020312a0
 * gate. */
extern int data_ov002_022cf1a8[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_020312a0(int a);
int func_ov002_021b9e48(int player, int slot) {
    if (func_020312a0(Ov002_GetSlotCardId(player, slot)) == 0)
        return 0;
    return *(int *)((char *)data_ov002_022cf1a8 + (player & 1) * 0x868 + slot * 20);
}
