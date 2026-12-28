/* gGpFirstNameKey (12 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\firstname\\" (11 chars + NUL).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a900 kind:load
 * to:0x02100820); Gpi_HandleProfileReply (relocs.txt from:0x0205b740 kind:load
 * to:0x02100820).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100820-0x0210082c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpFirstNameKey[12] = "\\firstname\\";
