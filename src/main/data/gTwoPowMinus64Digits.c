/* gTwoPowMinus64Digits (48 bytes, 4-aligned): string constant.
 * "542101086242752217003726400434970855712890625" (45 chars + NUL,
 * zero-padded to 48 bytes (automatic from array size > literal length)).
 * Reader(s): __two_exp (relocs.txt from:0x020b0aa8 kind:load
 * to:0x02102b48).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102b48-0x02102b78.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gTwoPowMinus64Digits[48] = "542101086242752217003726400434970855712890625";
