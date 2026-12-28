/* gWideInfString (8 bytes, 4-aligned): UTF-16LE wide string "INF\0"
 * (uppercase, unsigned) -- member 4 of 9 in the special-float-value
 * string family spanning 0x02102aa4-0x02102b00 ("0x0p0", "-INF",
 * "-inf", "INF", "inf", "-NAN", "-nan", "NAN", "nan"); siblings
 * 0x02102aa4/ab0/abc are carved separately (Group F1). Non-const:
 * main's .data spans 0x020c3bc0-0x02102c60 (delinks.txt line 4).
 * Consumers (relocs.txt from:/to: proven; transitive callee
 * wcscpy.s -- an ldrh/strh halfword copy loop that stops at
 * the first 0x0000 unit):
 *   - double2hex__wide.s:88 (_LIT4, decl :263) -- %a/%A hexfloat
 *     formatter, positive-infinity + uppercase (r6==0x41) branch.
 *     relocs.txt: from:0x020adce8 kind:load to:0x02102ac8 module:main.
 *   - float2str__wide.s:121 (_LIT4, decl :467) -- %e/%f/%g decimal
 *     formatter, positive-infinity + uppercase (ctype bit 0x200 of
 *     gWideCharClasses) branch.
 *     relocs.txt: from:0x020ae458 kind:load to:0x02102ac8 module:main.
 * Region-checked: NOT referenced by USA/JPN's func_020b0684.s (that
 * function's unrelated table touches 0x02102ac0, not 0x02102ac8).
 */
unsigned short gWideInfString[4] = {
    0x0049, 0x004e, 0x0046, 0x0000,
};
