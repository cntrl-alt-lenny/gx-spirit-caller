/* gGpiSearchEmailKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\email\\" (7 chars + NUL).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eab0 kind:load
 * to:0x02100ed8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100ed8-0x02100ee0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchEmailKey[8] = "\\email\\";
