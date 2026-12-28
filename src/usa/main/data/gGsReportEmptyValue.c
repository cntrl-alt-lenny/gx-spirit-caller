#include "../../game/network_text.h"

/* Bundle covers [0x0210168c..0x02101698) = 12 bytes.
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
char gGsReportEmptyValue[4] = "";

char gGsReportIndexedKeyFormat[8] = "%s%d";
