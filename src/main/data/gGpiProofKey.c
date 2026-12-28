/* gGpiProofKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\proof\\" (7 chars + NUL).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590e4 kind:load
 * to:0x021004dc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021004dc-0x021004e4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiProofKey[8] = "\\proof\\";
