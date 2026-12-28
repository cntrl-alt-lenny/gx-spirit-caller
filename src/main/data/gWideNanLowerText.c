/* gWideNanLowerText (8 bytes, 4-aligned): UTF-16LE wide string "nan\0"
 * (lowercase, unsigned) -- member 9 of 9 in the same family as
 * gWideInfString (see that file for the full family map; this is the
 * last member, immediately followed by the already-landed
 * gWideEmptyString at 0x02102b00). Non-const: main's .data spans
 * 0x020c3bc0-0x02102c60 (delinks.txt line 4).
 * Consumers (relocs.txt from:/to: proven; transitive callee
 * wcscpy.s, halfword copy loop):
 *   - double2hex__wide.s:129 (_LIT9, decl :268) -- %a/%A hexfloat
 *     formatter, positive-NaN + lowercase branch.
 *     relocs.txt: from:0x020adcfc kind:load to:0x02102af8 module:main.
 *   - float2str__wide.s:176 (_LIT9, decl :472) -- %e/%f/%g decimal
 *     formatter, positive-NaN + lowercase branch.
 *     relocs.txt: from:0x020ae46c kind:load to:0x02102af8 module:main.
 *
 * REGION VARIANCE WARNING (verified directly against real bytes, not
 * assumed): src/usa/main/func_020b0684.s and src/jpn/main/func_020b0684.s
 * (byte-identical .s files, unrelated function) also `.extern` this
 * exact symbol name as part of a 21-entry table. Extracting real bytes
 * from extract/usa/arm9/arm9.bin and extract/jpn/arm9/arm9.bin at
 * 0x02102af8 (USA and JPN identical) gives ASCII "15625\0\0\0" -- a
 * decimal-digit string, part of an unrelated dtoa/printf-style
 * powers-of-5 table -- NOT this UTF-16LE "nan" string. This carve is
 * EUR-only-safe: src/main/*.c (no region prefix) builds only for the
 * EUR region per tools/configure.py's _is_region_source_excluded rule;
 * USA/JPN keep using their own untouched func_020b0684.s. Do NOT reuse
 * this byte content if gWideNanLowerText is ever carved under
 * src/usa/main/ or src/jpn/main/ -- re-extract fresh from that
 * region's arm9.bin.
 */
unsigned short gWideNanLowerText[4] = {
    0x006e, 0x0061, 0x006e, 0x0000,
};
