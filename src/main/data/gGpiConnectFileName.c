/* gGpiConnectFileName (16 bytes, 4-aligned): string constant.
 * "gpiConnect.c" (12 chars + NUL, zero-padded to 16 bytes (automatic from
 * array size > literal length)).
 * Reader(s): Gpi_PollServerConnect (relocs.txt from:0x02058a00 kind:load
 * to:0x021003b0); Gpi_OpenConnectionSockets (relocs.txt from:0x02059d10 kind:load
 * to:0x021003b0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021003b0-0x021003c0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectFileName[16] = "gpiConnect.c";
