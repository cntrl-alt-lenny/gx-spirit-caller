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
unsigned int gGsReportEmptyValue[1] = {
    0x00000000,  /* "...." */
};

unsigned int gGsReportIndexedKeyFormat[2] = {
    0x64257325,  /* "%s%d" */
    0x00000000,  /* "...." */
};
