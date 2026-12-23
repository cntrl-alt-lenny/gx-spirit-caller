/* data_020fff14 (4 bytes, 4-aligned): GameSpy-style key/value protocol token. "\\t\\" (3 chars + NUL).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020fff14-0x020fff18. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (data_ov008_021b263c.c).
 */
char data_020fff14[4] = "\\t\\";
