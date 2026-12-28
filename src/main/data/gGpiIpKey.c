/* gGpiIpKey (8 bytes, 4-aligned): string constant.
 * "|ip|" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): Gpi_HandleBuddyMessage (relocs.txt from:0x02057720 kind:load
 * to:0x0210006c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x0210006c-0x02100074.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiIpKey[8] = "|ip|";
