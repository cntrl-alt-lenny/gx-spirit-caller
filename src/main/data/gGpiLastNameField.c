/* gGpiLastNameField (8 bytes, 4-aligned): string constant.
 * "last" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_ProcessSearchOperation (relocs.txt from:0x0205f82c kind:load
 * to:0x021010a0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021010a0-0x021010a8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiLastNameField[8] = "last";
