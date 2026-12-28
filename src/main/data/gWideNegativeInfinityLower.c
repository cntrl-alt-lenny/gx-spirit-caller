/* gWideNegativeInfinityLower (12 bytes, 4-aligned): UTF-16LE NUL-terminated wide
 * string "-inf" (negative infinity, lowercase form for %a/%e/%f/%g),
 * 6 x unsigned short (4 code units + NUL + one extra padding NUL unit,
 * mirroring gWideUpperNegativeInfText's "-INF" sibling). Third of the 9-member
 * special-float-value string family; see gWideHexFloatZeroText's header comment
 * for the family layout and type-convention rationale.
 * Consumers: double2hex__wide (%a/%A hexfloat), src/main/double2hex__wide.s:80
 * (_LIT3, lowercase-format branch) (relocs.txt:18610 from:0x020adce4
 * kind:load to:0x02102abc module:main); also float2str__wide (%e/%f/%g
 * decimal), src/main/float2str__wide.s:105 (_LIT3) (relocs.txt:18635
 * from:0x020ae454 kind:load to:0x02102abc module:main).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned short gWideNegativeInfinityLower[6] = {
    0x002d, 0x0069, 0x006e, 0x0066, 0x0000, 0x0000,
};
