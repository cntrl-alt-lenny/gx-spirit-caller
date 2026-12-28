#include <nitro/mi.h>

extern int gOsLocksInitDone;
typedef struct { unsigned int word; unsigned short owner; unsigned short status; } Shared;
extern int Os_LockWord(int, int, int);
struct OSLockWord;
extern int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void));
/* Assembly helpers use r0 for delay and r0-r2 for fill. */
extern void WaitByLoop(int count);
void Os_InitLocks(void) {

    if (gOsLocksInitDone != 0) return;
    gOsLocksInitDone = 1;
    *(unsigned int *)0x027ffff0 = 0;
    Os_LockWord(0x7e, 0x027ffff0, 0);
    Shared *shared = (Shared *)0x027ffff0;
    while (shared->status != 0) {
        WaitByLoop(0x400);
    }
    *(unsigned int *)0x027fffb0 = 0xffffffff;
    *(unsigned int *)0x027fffb4 = 0xffff0000;
    Fill32(0, (void *)0x027fffc0, 0x28);
    *(volatile unsigned short *)0x04000204 |= 0x800;
    *(volatile unsigned short *)0x04000204 |= 0x80;
    Os_UnlockWord(0x7e, (struct OSLockWord *)0x027ffff0, 0);
    Os_LockWord(0x7f, 0x027ffff0, 0);
}




