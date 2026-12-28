/* gGpiStatusStringKey (8 bytes, 4-aligned): string constant.
 * "|ss|" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_HandleBuddyMessage (relocs.txt from:0x02057718 kind:load
 * to:0x0210005c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210005c-0x02100064.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiStatusStringKey[8] = "|ss|";
