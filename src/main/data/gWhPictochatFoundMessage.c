/* gWhPictochatFoundMessage (24 bytes, 4-aligned): string constant.
 * "pictochat parent find\n" (22 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): WH_StateOutStartScan (relocs.txt from:0x0201fb7c kind:load
 * to:0x020c661c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c661c-0x020c6634.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhPictochatFoundMessage[24] = "pictochat parent find\n";
