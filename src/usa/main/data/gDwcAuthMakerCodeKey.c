/* gDwcAuthMakerCodeKey (8 bytes, 4-aligned): string constant. "makercd" (7 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020fe5e8-0x020fe5f0. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthMakerCodeKey[8] = "makercd";
