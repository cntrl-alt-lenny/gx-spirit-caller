/* Bundle covers [0x02102100..0x02102108) = 8 bytes. Originally a
 * 4-byte single-int TU holding `0x2a`; extended
 * to absorb the adjacent 4-byte value=0 placeholder so it lands in
 * .data instead of mwcc-routing to .bss.
 */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
unsigned int gG3dPrjmapTexParamCommand[1] = {
    0x0000002a,
};

unsigned int gG3dPrjMapTexImageParam[1] = {
    0x00000000,
};
