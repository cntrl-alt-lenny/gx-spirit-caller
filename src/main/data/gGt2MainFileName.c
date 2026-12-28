/* gGt2MainFileName (12 bytes, 4-aligned): string constant.
 * "gt2Main.c" (9 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gt2_GetConnectionData (relocs.txt from:0x020624c4 kind:load
 * to:0x02101524); Gt2_SetConnectionData (relocs.txt from:0x02062504 kind:load
 * to:0x02101524).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101524-0x02101530.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2MainFileName[12] = "gt2Main.c";
