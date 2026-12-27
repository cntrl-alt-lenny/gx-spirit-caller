/* data_02100838 (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\homepage\\" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a908 kind:load
 * to:0x02100838); Gpi_HandleProfileReply (relocs.txt from:0x0205b74c kind:load
 * to:0x02100838).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100838-0x02100844.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_02100838[12] = "\\homepage\\";
