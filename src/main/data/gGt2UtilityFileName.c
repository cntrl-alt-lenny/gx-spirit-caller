/* gGt2UtilityFileName (16 bytes, 4-aligned): string constant.
 * "gt2Utility.c" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gt2_ParseEndpoint (relocs.txt from:0x02064f78 kind:load
 * to:0x02101578).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101578-0x02101588.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGt2UtilityFileName[16] = "gt2Utility.c";
