/* data_021004b8 (4 bytes, 4-aligned): string constant. "@" (1 chars + NUL, zero-padded to 4 bytes
 * (automatic from array size > literal length)). No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x021004b8-0x021004bc. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (data_ov008_021b263c.c).
 */
char data_021004b8[4] = "@";
