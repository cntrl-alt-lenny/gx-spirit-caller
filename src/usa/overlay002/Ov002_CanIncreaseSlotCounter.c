/* Ov002_CanIncreaseSlotCounter: gated threshold test — false unless func_02030e50 (of
 * the current handle) is nonzero, Ov002_GetSlotCounterBelowLimit is non-negative, and that
 * value exceeds player (arg0&1)'s cf0c8 row-arg1 u16. */
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_02030e50(int id);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int data_ov002_022cf0c8[];
int Ov002_CanIncreaseSlotCounter(int arg0, int arg1) {
    int t = func_02030e50(Ov002_GetSlotCardId(arg0, arg1));
    if (t != 0 && Ov002_GetSlotCounterBelowLimit(arg0, arg1) >= 0)
        return t > (unsigned short)*(int *)((char *)data_ov002_022cf0c8 + (arg0 & 1) * 0x868 + arg1 * 20);
    return 0;
}
