/* func_ov002_021b9e00: guarded per-player 0x868 read (Cluster A). If
 * Card_GetMaxCounters accepts the current Ov002_GetSlotCardId handle, returns the
 * int at row arg1 of player (arg0&1)'s cf1a8 table; else 0. */
extern int data_ov002_022cf1a8[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetMaxCounters(int card);
int func_ov002_021b9e00(int arg0, int arg1) {
    if (Card_GetMaxCounters(Ov002_GetSlotCardId(arg0, arg1)) == 0)
        return 0;
    return *(int *)((char *)data_ov002_022cf1a8 + (arg0 & 1) * 0x868 + arg1 * 20);
}
