/* gGpiBuddyMessagePrefix (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\bm\\" (4 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_ProcessServerMessages (relocs.txt from:0x02056584 kind:load
 * to:0x020ffed8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffed8-0x020ffee0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBuddyMessagePrefix[8] = "\\bm\\";
