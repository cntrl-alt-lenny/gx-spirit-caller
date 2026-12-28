/* gGpiEmailKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\email\\" (7 chars + NUL).
 * Reader(s): Gpi_SetProfileTextField (relocs.txt from:0x0205a8f4 kind:load
 * to:0x0210080c); Gpi_HandleProfileReply (relocs.txt from:0x0205b73c kind:load
 * to:0x0210080c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210080c-0x02100814.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiEmailKey[8] = "\\email\\";
