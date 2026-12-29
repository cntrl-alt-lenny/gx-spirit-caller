/* Os_IsTickInitialised: read u16 at gOSi_IsTickInitialised+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

#include "game/system_start.h"

extern char gOSi_IsTickInitialised[];

unsigned int Os_IsTickInitialised(void) {
    return *(unsigned short *)gOSi_IsTickInitialised;
}
