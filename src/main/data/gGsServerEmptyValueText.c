/* Bundle covers [0x02101d5c..0x02101d68) = 12 bytes.
 * The leading 4 zero bytes (value=0 W6-rejected candidate) and the
 * non-zero neighbour content are claimed together so the .data
 * section contains non-zero bytes — forcing mwcc to emit into
 * .data instead of the default .bss for all-zero TUs.
 *
 * patch_module_literals.py resolves the absorbed-placeholder
 * kind:load relocs post-link on arm9.bin.
 *
 * Subsumed placeholders + their kind:load reloc origins:
 *   - 0x02101d5c: from 0x0206888c
 *   - 0x02101d60: from 0x02068aac
 */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
unsigned int gGsServerEmptyValueText[1] = {
    0x00000000,  /* "...." */
};

unsigned int gGsServerPingKey[2] = {
    0x676e6970,  /* "ping" */
    0x00000000,  /* "...." */
};
