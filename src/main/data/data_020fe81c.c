/* data_020fe81c (32 bytes, 4-aligned): string constant.
 * "ALLOC result->entry[i].label" (28 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): DwcHttp_AddResponseField (relocs.txt from:0x02041238 kind:load
 * to:0x020fe81c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe81c-0x020fe83c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_020fe81c[32] = "ALLOC result->entry[i].label";
