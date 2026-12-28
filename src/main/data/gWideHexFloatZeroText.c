/* gWideHexFloatZeroText (12 bytes, 4-aligned): UTF-16LE NUL-terminated wide
 * string "0x0p0" (hexfloat rendering of a zero mantissa/exponent, i.e.
 * the %a/%A formatter's fixed-text output for the value 0.0), 6 x
 * unsigned short (5 code units + NUL, already 4-aligned so no padding
 * unit is needed -- contrast gWideUpperNegativeInfText/gWideNegativeInfinityLower below, which
 * DO carry one padding NUL). First of a 9-member special-float-value
 * string family spanning 0x02102aa4-0x02102b00 (92 bytes -- the
 * delinks.txt gap between gRandSeed.c and gWideEmptyString.c matches
 * exactly); the other 6 members (gWideInfString..gWideNanLowerText) are a
 * separate carve (Group F2). Declared as a plain unsigned short[] hex
 * initializer (matching this project's existing u16-table convention,
 * e.g. gWideCharClasses.c / data_020b46a0.c) rather than a quoted string
 * literal -- no established wide-string-literal precedent exists in
 * this codebase, and the raw-hex form sidesteps any mwcc
 * source-charset transcoding risk (same reasoning as
 * gOv004_FriendCodeFormat.c's Shift-JIS convention, generalized to
 * UTF-16LE).
 * Consumer: double2hex__wide (%a/%A wide hexfloat formatter),
 * src/main/double2hex__wide.s:57 (_LIT1, `wcscpy(dst,
 * gWideHexFloatZeroText)` -- a u16-stride wide strcpy, taken on the
 * value-is-zero path) (relocs.txt:18608 from:0x020adcdc kind:load
 * to:0x02102aa4 module:main).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned short gWideHexFloatZeroText[6] = {
    0x0030, 0x0078, 0x0030, 0x0070, 0x0030, 0x0000,
};
