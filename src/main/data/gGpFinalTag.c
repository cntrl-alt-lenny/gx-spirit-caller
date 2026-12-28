/* gGpFinalTag (8 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\final\\" (7 chars + NUL).
 * Reader(s): Gp_SetStatus (relocs.txt from:0x02055650 kind:load
 * to:0x020ffc4c); Gp_RequestBuddy (relocs.txt from:0x02055c00 kind:load
 * to:0x020ffc4c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffc4c-0x020ffc54.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpFinalTag[8] = "\\final\\";
