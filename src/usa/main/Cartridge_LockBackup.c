/* Cartridge_LockBackup: `lock_id` takes the card for target 2, and waits until it is free. */

extern void CARDi_LockResource(int lockId, int resource);

void Cartridge_LockBackup(int lock_id) {
    CARDi_LockResource(lock_id, 0x2);
}
