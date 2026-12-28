/* gMinusNanLowerText (8 bytes, 4-aligned): string constant.
 * "-nan" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): double2hex (relocs.txt from:0x020a84b8 kind:load
 * to:0x02102a88); float2str (relocs.txt from:0x020a8d40 kind:load
 * to:0x02102a88).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102a88-0x02102a90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gMinusNanLowerText[8] = "-nan";
