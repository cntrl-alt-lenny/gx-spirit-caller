/* Bundle covers [0x020ffc5c..0x020ffc70) = 20 bytes.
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
unsigned int gGpEmptyString[1] = {
    0x00000000,  /* "...." */
};

unsigned int gGpInvalidFunctionError[4] = {
    0x61766e49,  /* "Inva" */
    0x2064696c,  /* "lid " */
    0x636e7566,  /* "func" */
    0x0000002e,  /* "...." */
};
