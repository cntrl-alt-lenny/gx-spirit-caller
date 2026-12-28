/* gDwcMatchHostCapacityKey (4 bytes, 4-aligned): string constant.
 * "SCM" (3 chars + NUL).
 * Reader(s): DwcMatch_PublishHostCapacity (relocs.txt from:0x0204f8e4 kind:load
 * to:0x020ffa58).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffa58-0x020ffa5c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchHostCapacityKey[4] = "SCM";
