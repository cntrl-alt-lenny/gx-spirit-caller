/* data_02100bd8 (4 bytes, 4-aligned): string constant. "PR" (2 chars + NUL, zero-padded to 4 bytes
 * (automatic from array size > literal length)). No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x02100bd8-0x02100bdc. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (data_ov008_021b263c.c).
 */
char data_02100bd8[4] = "PR";
