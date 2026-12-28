/* gHttpFormFieldSeparator (4 bytes, 4-aligned): string constant.
 * "&" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): DwcHttp_ParseResponse (relocs.txt from:0x020410e8 kind:load
 * to:0x020fe818).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe818-0x020fe81c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gHttpFormFieldSeparator[4] = "&";
