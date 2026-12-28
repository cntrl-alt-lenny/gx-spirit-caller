/* gGpStatStringKey (16 bytes, 4-aligned): GameSpy-style key/value protocol
 * token.
 * "\\statstring\\" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gp_SetStatus (relocs.txt from:0x02055648 kind:load
 * to:0x020ffcb4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffcb4-0x020ffcc4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpStatStringKey[16] = "\\statstring\\";
