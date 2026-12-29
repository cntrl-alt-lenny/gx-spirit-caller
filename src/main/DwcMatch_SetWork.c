/* DwcMatch_SetWork: write u32 at gDwcMatchWork+0x0.
 *
 * 3-insn 0x10 sibling of the `Sleep_IsDisabled` cluster, but a
 * different SHAPE than the load+offset template — see PR #247 for
 * the cluster shape-discrimination intel.
 */

#include "game/dwc_peers.h"

extern char gDwcMatchWork[];

void DwcMatch_SetWork(void *p) {
    *(void **)gDwcMatchWork = p;
}
