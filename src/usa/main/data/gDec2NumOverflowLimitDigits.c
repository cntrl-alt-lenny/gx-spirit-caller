/* gDec2NumOverflowLimitDigits (40 bytes, 4-aligned): string constant.
 * "179769313486231580793728714053034151" (36 chars + NUL, zero-padded to 40 bytes (automatic from
 * array size > literal length)). No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x02102b3c-0x02102b64. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDec2NumOverflowLimitDigits[40] = "179769313486231580793728714053034151";
