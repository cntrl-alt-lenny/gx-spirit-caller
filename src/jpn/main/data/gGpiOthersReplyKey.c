/* gGpiOthersReplyKey (8 bytes, 4-aligned): string constant. "others" (6 chars + NUL, zero-padded to 8
 * bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x02100fa4-0x02100fac. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiOthersReplyKey[8] = "others";
