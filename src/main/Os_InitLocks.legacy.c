#include "game/os_state.h"
#include <nitro/os_lock.h>
#include "game/cartridge_slot.h"
#include "game/hw_registers.h"
#include "game/system_start.h"
#include <nitro/mi.h>

extern int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void));
void Os_InitLocks(void) {

    if (gOsLocksInitDone != 0) {
        return;
    }
    gOsLocksInitDone = 1;
    *(unsigned int *)0x027ffff0 = 0;
    Os_LockWord(0x7e, 0x027ffff0, 0);
    OSLockWord *shared = (OSLockWord *)0x027ffff0;
    while (shared->unk6 != 0) {
        WaitByLoop(0x400);
    }
    *(unsigned int *)0x027fffb0 = 0xffffffff;
    *(unsigned int *)0x027fffb4 = 0xffff0000;
    Fill32(0, (void *)0x027fffc0, 0x28);
    REG_EXMEMCNT |= EXMEMCNT_CARD_ARM7;
    REG_EXMEMCNT |= EXMEMCNT_CARTRIDGE_ARM7;
    Os_UnlockWord(0x7e, (struct OSLockWord *)0x027ffff0, 0);
    Os_LockWord(0x7f, 0x027ffff0, 0);
}

