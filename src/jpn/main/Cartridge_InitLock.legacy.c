#include "../game/cartridge_slot.h"
#include <nitro/os_lock.h>

/* One 32-bit word, filled from a fixed address. */
#define CPU_FILL_ONE_WORD 0x05000001

extern void CpuSet(const void *src, void *dst, unsigned int lenMode);

void Cartridge_InitLock(void) {
    int zero = 0;

    CpuSet(&zero, &gCtrdgInitState, CPU_FILL_ONE_WORD);
    gCtrdgInitState.lockId = OS_GetLockID();
}
