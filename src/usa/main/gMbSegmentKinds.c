#include "../game/system_values.h"

/* gMbSegmentKinds -- 3-entry dispatch-tag table (12 bytes).
 *
 * Consumed by 3 sibling functions (Mb_CheckSegmentAddress, Mb_CheckLoadRange) via
 * a runtime-computed `base + idx*4` word load, and walked in a real loop
 * in Mb_BuildGameLayout with a hard `cmp r9,#0x3` bound -- element count 3
 * is loop-bound-proven, not just size-inferred. Each word is dispatched
 * via Mb_SetSegmentLayout's `cmp r1,#0/#1/#2` to 3 distinct handlers.
 */

const int gMbSegmentKinds[3] = {
    2, 0, 1,
};
