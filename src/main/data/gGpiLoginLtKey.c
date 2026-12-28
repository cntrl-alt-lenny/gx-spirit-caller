/* gGpiLoginLtKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\lt\\" (4 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandleLoginReply (relocs.txt from:0x020590d0 kind:load
 * to:0x02100488).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100488-0x02100490.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLoginLtKey[8] = "\\lt\\";
