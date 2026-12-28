/* gGpiBufferFileName (12 bytes, 4-aligned): string constant.
 * "gpiBuffer.c" (11 chars + NUL).
 * Reader(s): Gpi_FlushOutputBuffer (relocs.txt from:0x02057ae4 kind:load
 * to:0x021000d0); Gpi_FillInputBuffer (relocs.txt from:0x02057d00 kind:load
 * to:0x021000d0); Gpi_SendPeerBytes (relocs.txt from:0x02057e58 kind:load
 * to:0x021000d0); +3 more reader(s), same relocs.txt to:0x021000d0.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021000d0-0x021000dc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiBufferFileName[12] = "gpiBuffer.c";
