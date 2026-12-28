/* gGpiConnectionHostError (52 bytes, 4-aligned): string constant.
 * "Could not resolve connection mananger host name." (48 chars + NUL,
 * zero-padded to 52 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_OpenConnectionSockets (relocs.txt from:0x02059d08 kind:load
 * to:0x021006c4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021006c4-0x021006f8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiConnectionHostError[52] = "Could not resolve connection mananger host name.";
