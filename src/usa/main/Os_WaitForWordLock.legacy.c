#include "../game/cartridge_slot.h"
#include "../game/system_start.h"

struct OSLockWord;
int Os_WaitForWordLock(int a, int b, int c, int d) {
    int result = OSi_DoTryLockByWord(a, (struct OSLockWord *)b, (void (*)(void))c, d);
    if (result <= 0) {
        return result;
    }
    do {
        WaitByLoop(0x400);
        result = OSi_DoTryLockByWord(a, (struct OSLockWord *)b, (void (*)(void))c, d);
    } while (result > 0);
    return result;
}
