/* gGpiMessageKey (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\msg\\" (5 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_AppendBuddyMessage (relocs.txt from:0x02056d14 kind:load
 * to:0x020ffff8); Gpi_HandleBuddyMessage (relocs.txt from:0x02057704 kind:load
 * to:0x020ffff8).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffff8-0x02100000.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiMessageKey[8] = "\\msg\\";
