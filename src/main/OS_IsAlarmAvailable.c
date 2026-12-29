/* OS_IsAlarmAvailable: read u16 at gOsAlarmAvailable+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

#include "game/alarm_ops.h"

extern char gOsAlarmAvailable[];

unsigned int OS_IsAlarmAvailable(void) {
    return *(unsigned short *)gOsAlarmAvailable;
}
