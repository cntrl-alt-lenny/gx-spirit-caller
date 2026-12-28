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
unsigned int gGt2EmptyString[1] = {
    0x00000000,  /* "...." */
};

unsigned int gGt2HostNameLengthAssertText[8] = {
    0x206e656c,  /* "len " */
    0x5447203c,  /* "< GT" */
    0x535f3249,  /* "I2_S" */
    0x4b434154,  /* "TACK" */
    0x534f485f,  /* "_HOS" */
    0x4e454c54,  /* "TLEN" */
    0x58414d5f,  /* "_MAX" */
    0x00000000,  /* "...." */
};
