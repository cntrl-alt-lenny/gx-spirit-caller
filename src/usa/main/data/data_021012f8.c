/* Bundle covers [0x021012f8..0x02101304) = 12 bytes.
 * The leading 4 zero bytes (value=0 W6-rejected candidate) and the
 * non-zero neighbour content are claimed together so the .data
 * section contains non-zero bytes — forcing mwcc to emit into
 * .data instead of the default .bss for all-zero TUs.
 *
 * patch_module_literals.py resolves the absorbed-placeholder
 * kind:load relocs post-link on arm9.bin.
 */

unsigned int data_021012f8[3] = {
    0x00000000,  /* "...." */
    0x70746567,  /* "getp" */
    0x00726469,  /* "idr." */
};
