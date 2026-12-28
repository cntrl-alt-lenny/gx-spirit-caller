/* gGpi_SexKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\sex\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a928 kind:load
 * to:0x02100884); Gpi_SetProfileNumericField (relocs.txt from:0x0205adf4 kind:load
 * to:0x02100884); Gpi_HandleProfileReply (relocs.txt from:0x0205b768 kind:load
 * to:0x02100884).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100884-0x0210088c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpi_SexKey[8] = "\\sex\\";
