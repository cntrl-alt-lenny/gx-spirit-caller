/* gGpiSearchNickReplyKey (8 bytes, 4-aligned): string constant. "nick" (4 chars + NUL, zero-padded to
 * 8 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span
 * (plain text, not pointers) -- relocs.txt cross-checked over 0x02100f08-0x02100f10. Not const: ground
 * truth section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchNickReplyKey[8] = "nick";
