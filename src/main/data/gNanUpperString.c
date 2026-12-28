/* gNanUpperString (4 bytes, 4-aligned): string constant.
 * "NAN" (3 chars + NUL).
 * Reader(s): double2hex (relocs.txt from:0x020a84bc kind:load
 * to:0x02102a90); float2str (relocs.txt from:0x020a8d44 kind:load
 * to:0x02102a90).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102a90-0x02102a94.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gNanUpperString[4] = "NAN";
