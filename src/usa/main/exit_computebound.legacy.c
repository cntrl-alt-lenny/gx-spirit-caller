/* exit_computebound: bounds-checked forward to OS_SetThreadPriority. OS_SetThreadPriority itself saves
 * BOTH incoming registers in its own first two instructions (a genuine 2-argument function), and this
 * caller's `mov r1, r0` at entry forwards the incoming id untouched all the way to the call, matching
 * that arity exactly.
 */
#include <nitro/os_sync.h>

extern void *data_021a62f0[];

void exit_computebound(int id) {
    if ((unsigned int)id >= 0x20) return;
    OS_SetThreadPriority(data_021a62f0[1], id);
}
