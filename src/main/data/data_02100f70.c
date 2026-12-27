/* data_02100f70 (16 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\uniquesearch\\" (14 chars + NUL, zero-padded to 16 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eaec kind:load
 * to:0x02100f70).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100f70-0x02100f80.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_02100f70[16] = "\\uniquesearch\\";
