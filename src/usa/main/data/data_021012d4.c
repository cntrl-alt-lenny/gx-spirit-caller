/* data_021012d4 (4 bytes, 4-aligned): string constant. "pid" (3 chars + NUL). No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x021012d4-0x021012d8. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (data_ov008_021b263c.c).
 */
char data_021012d4[4] = "pid";
