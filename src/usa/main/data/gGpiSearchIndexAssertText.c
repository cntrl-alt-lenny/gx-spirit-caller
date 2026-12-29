/* gGpiSearchIndexAssertText (32 bytes, 4-aligned): string constant. "num < iconnection->numSearches"
 * (30 chars + NUL, zero-padded to 32 bytes (automatic from array size > literal length)). Reader(s):
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x02100d50-0x02100d70. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchIndexAssertText[32] = "num < iconnection->numSearches";
