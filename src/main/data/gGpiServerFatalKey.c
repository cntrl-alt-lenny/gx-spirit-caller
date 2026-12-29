/* gGpiServerFatalKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\fatal\\" (7 chars + NUL).
 * Reader(s): Gpi_HandleServerError (relocs.txt from:0x020604a0 kind:load
 * to:0x02101330).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101330-0x02101338.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerFatalKey[8] = "\\fatal\\";
