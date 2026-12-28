/* gInfinityText (4 bytes, 4-aligned): string constant.
 * "inf" (3 chars + NUL).
 * Reader(s): double2hex (relocs.txt from:0x020a84b0 kind:load
 * to:0x02102a7c); float2str (relocs.txt from:0x020a8d38 kind:load
 * to:0x02102a7c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102a7c-0x02102a80.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gInfinityText[4] = "inf";
