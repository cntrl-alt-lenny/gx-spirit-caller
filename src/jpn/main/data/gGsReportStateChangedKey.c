/* gGsReportStateChangedKey (16 bytes, 4-aligned): string constant. "statechanged" (12 chars + NUL,
 * zero-padded to 16 bytes (automatic from array size > literal length)). Reader(s): No outgoing relocs
 * in this span (plain text, not pointers) -- relocs.txt cross-checked over 0x0210163c-0x0210164c. Not
 * const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const char[]
 * convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportStateChangedKey[16] = "statechanged";
