/* gGpiNicksDoneKey (8 bytes, 4-aligned): string constant.
 * "ndone" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205eb44 kind:load
 * to:0x0210104c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210104c-0x02101054.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiNicksDoneKey[8] = "ndone";
