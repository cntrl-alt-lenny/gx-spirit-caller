/* gDwcAuthCookieHeader (12 bytes, 4-aligned): string constant. "Set-Cookie" (10 chars + NUL, zero-
 * padded to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in
 * this span (plain text, not pointers) -- relocs.txt cross-checked over 0x020fe544-0x020fe550. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthCookieHeader[12] = "Set-Cookie";
