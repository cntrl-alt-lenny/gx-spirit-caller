/* gDwcAuthIngameNameKey (12 bytes, 4-aligned): string constant. "ingamesn" (8 chars + NUL, zero-padded
 * to 12 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs in this
 * span (plain text, not pointers) -- relocs.txt cross-checked over 0x020fe4f0-0x020fe4fc. Not const:
 * ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthIngameNameKey[12] = "ingamesn";
