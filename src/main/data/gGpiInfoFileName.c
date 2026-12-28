/* gGpiInfoFileName (12 bytes, 4-aligned): string constant.
 * "gpiInfo.c" (9 chars + NUL, zero-padded to 12 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandleProfileReply (relocs.txt from:0x0205b72c kind:load
 * to:0x02100a20); Gpi_UnpackDate (relocs.txt from:0x0205ba54 kind:load
 * to:0x02100a20).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100a20-0x02100a2c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInfoFileName[12] = "gpiInfo.c";
