/* data_020ff880 (4 bytes, 4-aligned): string constant. "SCM" (3 chars + NUL). No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020ff880-0x020ff884. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (data_ov008_021b263c.c).
 */
char data_020ff880[4] = "SCM";
