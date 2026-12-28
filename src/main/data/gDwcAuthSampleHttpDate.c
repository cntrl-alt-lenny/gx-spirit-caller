/* gDwcAuthSampleHttpDate (32 bytes, 4-aligned): string constant.
 * "Fri, 03 Mar 2006 01:28:13 GMT" (29 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): DwcAuth_SetServerTimeOffset (relocs.txt from:0x02043714 kind:load
 * to:0x020fec28).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fec28-0x020fec48.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthSampleHttpDate[32] = "Fri, 03 Mar 2006 01:28:13 GMT";
