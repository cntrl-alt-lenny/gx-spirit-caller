#include "../../game/network_text.h"

/* Bundle covers [0x02101474..0x02101498) = 36 bytes.
 * The leading 4 zero bytes (value=0 W6-rejected candidate) and the
 * non-zero neighbour content are claimed together so the .data
 * section contains non-zero bytes — forcing mwcc to emit into
 * .data instead of the default .bss for all-zero TUs.
 *
 * patch_module_literals.py resolves the absorbed-placeholder
 * kind:load relocs post-link on arm9.bin.
 */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char gGt2EmptyString[4] = "";

char gGt2HostNameLengthAssertText[32] = "len < GTI2_STACK_HOSTLEN_MAX";
