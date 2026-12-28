/* gWideHexFloatZeroText (12 bytes, 4-aligned): UTF-16LE NUL-terminated wide string "0x0p0" (hexfloat
 * rendering of a zero mantissa/exponent, i.e. the %a/%A formatter's fixed-text output for the value
 * 0.0), 6 x unsigned short (5 code units + NUL, already 4-aligned so no padding unit is needed --
 * contrast gWideUpperNegativeInfText/gWideNegativeInfinityLower below, which DO carry one padding
 * NUL). First of a 9-member special-float-value string family spanning 0x021029c4-0x02102a20 (92 bytes
 * -- the delinks.txt gap between gRandSeed.c and gWideEmptyString.c matches exactly); the other 6
 * members (gWideInfString..gWideNanLowerText) are a separate carve (Group F2). Not const: original
 * section is .data (delinks.txt line 4), not .rodata.
 */
unsigned short gWideHexFloatZeroText[6] = {
    0x0030, 0x0078, 0x0030, 0x0070, 0x0030, 0x0000,
};
