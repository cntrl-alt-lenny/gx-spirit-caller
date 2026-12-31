/* Link_SetKind: write u32 at gLinkKind+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

#include "../game/wifi_data.h"
#include "../game/wifi_link.h"

void Link_SetKind(int p) {
    gLinkKind = p;
}
