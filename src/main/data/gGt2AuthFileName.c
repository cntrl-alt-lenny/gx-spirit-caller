/* gGt2AuthFileName (12 bytes, 4-aligned): string constant.
 * "gt2Auth.c" (9 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gt2_MakeChallenge (relocs.txt from:0x02061284 kind:load
 * to:0x02101424).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101424-0x02101430.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2AuthFileName[12] = "gt2Auth.c";
