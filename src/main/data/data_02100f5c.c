/* data_02100f5c (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\cdkey\\" (7 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eae4 kind:load
 * to:0x02100f5c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100f5c-0x02100f64.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_02100f5c[8] = "\\cdkey\\";
