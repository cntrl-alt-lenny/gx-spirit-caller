/* gWideUpperNegativeInfText (12 bytes, 4-aligned): UTF-16LE NUL-terminated wide
 * string "-INF" (negative infinity, uppercase form for %A/%E/%F/%G),
 * 6 x unsigned short (4 code units + NUL + one extra padding NUL unit,
 * since "-INF\0" is only 10 bytes and the next symbol, gWideNegativeInfinityLower,
 * must start 4-byte aligned). Second of the 9-member special-float-
 * value string family; see gWideHexFloatZeroText's header comment for the
 * family layout and type-convention rationale.
 * Consumers: double2hex__wide (%a/%A hexfloat), src/main/double2hex__wide.s:75
 * (_LIT2, uppercase-format branch) (relocs.txt:18609 from:0x020adce0
 * kind:load to:0x02102ab0 module:main); also float2str__wide (%e/%f/%g
 * decimal), src/main/float2str__wide.s:100 (_LIT2) (relocs.txt:18634
 * from:0x020ae450 kind:load to:0x02102ab0 module:main).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned short gWideUpperNegativeInfText[6] = {
    0x002d, 0x0049, 0x004e, 0x0046, 0x0000, 0x0000,
};
