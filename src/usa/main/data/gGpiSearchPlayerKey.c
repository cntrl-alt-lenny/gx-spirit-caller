/* gGpiSearchPlayerKey (4 bytes, 4-aligned): string constant. "psr" (3 chars + NUL). Reader(s): No
 * outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100f7c-0x02100f80. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchPlayerKey[4] = "psr";
