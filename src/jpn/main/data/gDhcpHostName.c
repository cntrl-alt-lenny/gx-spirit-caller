/* gDhcpHostName (12 bytes, 4-aligned): string constant. "NintendoDS" (10 chars + NUL, zero-padded to
 * 12 bytes (automatic from array size > literal length)). No outgoing relocs in this span (plain text,
 * not pointers) -- relocs.txt cross-checked over 0x02101dcc-0x02101dd8. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gDhcpHostName[12] = "NintendoDS";
