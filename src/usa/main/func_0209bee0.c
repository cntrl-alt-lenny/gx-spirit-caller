/* func_0209bee0: `lock_id` gives back the card, which it held for target 2. */

extern void CARDi_UnlockResource(int lock_id, int target);

void func_0209bee0(int lock_id) {
    CARDi_UnlockResource(lock_id, 0x2);
}
