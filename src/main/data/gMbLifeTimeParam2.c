/* gMbLifeTimeParam2 (4 bytes, 4-aligned): string constant.
 * "(" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): Mb_InitWork (relocs.txt from:0x020a416c kind:load
 * to:0x021026f0); Mb_HandleChildWirelessEvent (relocs.txt from:0x020a4a78 kind:load
 * to:0x021026f0); MBi_OnInitializeDone (relocs.txt from:0x020a5450 kind:load
 * to:0x021026f0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021026f0-0x021026f4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gMbLifeTimeParam2[4] = "(";
