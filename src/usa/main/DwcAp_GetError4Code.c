/* DwcAp_GetError4Code: const-return — `return -6` (encoded as mvn #5).
 *
 *     mvn r0, #0x5
 *     bx  lr
 *
 * `mvn` encodes ~5 = 0xfffffffa = -6 in one instruction.
 */

#include "../game/dwc_ap.h"

int DwcAp_GetError4Code(void) { return -6; }
