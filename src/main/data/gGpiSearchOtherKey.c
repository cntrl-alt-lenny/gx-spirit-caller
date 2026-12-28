/* gGpiSearchOtherKey (4 bytes, 4-aligned): string constant.
 * "o" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f824 kind:load
 * to:0x02101094).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101094-0x02101098.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiSearchOtherKey[4] = "o";
