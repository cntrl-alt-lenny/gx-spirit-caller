/* gGt2MainConnectionAssertText (12 bytes, 4-aligned): string constant.
 * "connection" (10 chars + NUL, zero-padded to 12 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gt2_GetConnectionData (relocs.txt from:0x020624c0 kind:load
 * to:0x02101518); Gt2_SetConnectionData (relocs.txt from:0x02062500 kind:load
 * to:0x02101518).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101518-0x02101524.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2MainConnectionAssertText[12] = "connection";
