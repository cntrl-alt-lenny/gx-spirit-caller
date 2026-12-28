/* gMinusInfLowerText (8 bytes, 4-aligned): string constant.
 * "-inf" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): double2hex (relocs.txt from:0x020a84a8 kind:load
 * to:0x02102a70); float2str (relocs.txt from:0x020a8d30 kind:load
 * to:0x02102a70).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102a70-0x02102a78.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gMinusInfLowerText[8] = "-inf";
