/* func_0209bfd4: `lock_id` gives back the card, which it held for target 2. */

extern void CARDi_UnlockResource(int lockId, int resource);

void func_0209bfd4(int lock_id) {
    CARDi_UnlockResource(lock_id, 0x2);
}
