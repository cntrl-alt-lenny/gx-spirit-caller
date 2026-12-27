/* func_ov002_021b9d68: sibling of func_ov002_021b9d20 with the func_0203124c
 * gate. */
extern int data_ov002_022cf0c8[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_0203124c(int a);
int func_ov002_021b9d68(int player, int slot) {
    if (func_0203124c(Ov002_GetSlotCardId(player, slot)) == 0)
        return 0;
    return *(int *)((char *)data_ov002_022cf0c8 + (player & 1) * 0x868 + slot * 20);
}
