#include <nitro/os_lock.h>

#define CARTRIDGE_BUS_LOCK ((OSLockWord *)0x027fffe8)

/* a3: not 0 switches the fast interrupts off as well */
extern int OSi_DoUnlockByWord(int lockId, OSLockWord *lock, void (*callback)(void), int a3);
extern void OSi_FreeCartridgeBus(void);

/* Returns 0, or -2 when lockId does not hold the bus of the cartridge slot. */
int Os_UnlockCartridgeBus(int lockId) {
    return OSi_DoUnlockByWord(lockId, CARTRIDGE_BUS_LOCK, OSi_FreeCartridgeBus, 1);
}
