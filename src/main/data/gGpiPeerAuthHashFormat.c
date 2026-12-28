/* gGpiPeerAuthHashFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s%d%d" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): Gpi_HandlePeerAuth (relocs.txt from:0x0205d150 kind:load
 * to:0x02100d18).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02100d18-0x02100d20.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiPeerAuthHashFormat[8] = "%s%d%d";
