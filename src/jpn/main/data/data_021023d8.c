/* data_021023d8 (4 bytes, 4-aligned): string constant. "rom" (3 chars + NUL). No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021023d8-0x021023dc. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (data_ov008_021b263c.c).
 */
char data_021023d8[4] = "rom";
