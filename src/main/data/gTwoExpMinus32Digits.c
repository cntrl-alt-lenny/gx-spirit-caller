/* gTwoExpMinus32Digits (24 bytes, 4-aligned): string constant.
 * "23283064365386962890625" (23 chars + NUL).
 * Reader(s): __two_exp (relocs.txt from:0x020b0ab0 kind:load
 * to:0x02102ba0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102ba0-0x02102bb8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gTwoExpMinus32Digits[24] = "23283064365386962890625";
