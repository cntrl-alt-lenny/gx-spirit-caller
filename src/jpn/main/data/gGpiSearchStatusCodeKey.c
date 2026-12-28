/* gGpiSearchStatusCodeKey (12 bytes, 4-aligned): string constant. "statuscode" (10 chars + NUL, zero-
 * padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x02100f88-0x02100f94. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchStatusCodeKey[12] = "statuscode";
