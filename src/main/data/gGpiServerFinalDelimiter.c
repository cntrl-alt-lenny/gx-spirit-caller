/* gGpiServerFinalDelimiter (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\final\\" (7 chars + NUL).
 * Reader(s): Gpi_ProcessServerMessages (relocs.txt from:0x02056570 kind:load
 * to:0x020ffe84).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffe84-0x020ffe8c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiServerFinalDelimiter[8] = "\\final\\";
