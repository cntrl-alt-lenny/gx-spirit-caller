/* gWhWepKeyStartChildFailedLog (48 bytes, 4-aligned): string constant.
 * "WH_StateOutSetChildWEPKey : startchild failed\n" (46 chars + NUL,
 * zero-padded to 48 bytes (automatic from array size > literal length)).
 * Reader(s): WH_StateOutSetChildWEPKey (relocs.txt from:0x0201fd20 kind:load
 * to:0x020c6698).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6698-0x020c66c8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhWepKeyStartChildFailedLog[48] = "WH_StateOutSetChildWEPKey : startchild failed\n";
