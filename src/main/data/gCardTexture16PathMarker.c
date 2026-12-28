/* gCardTexture16PathMarker (12 bytes, 4-aligned): file/archive path string.
 * "/card16/" (8 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): LoadQueue_Run (relocs.txt from:0x02023178 kind:load
 * to:0x020c689c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c689c-0x020c68a8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardTexture16PathMarker[12] = "/card16/";
