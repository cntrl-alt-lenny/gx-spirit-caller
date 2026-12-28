/* gGpiDateKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\date\\" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandleBuddyMessage (relocs.txt from:0x020576fc kind:load
 * to:0x02100034).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100034-0x0210003c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiDateKey[8] = "\\date\\";
