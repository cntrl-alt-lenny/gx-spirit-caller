/* gWhChildKeyShareFailedText (40 bytes, 4-aligned): string constant.
 * "WH_StateInStartChildKeyShare failed\n" (36 chars + NUL, zero-padded to
 * 40 bytes (automatic from array size > literal length)).
 * Reader(s): WH_StateOutStartChildMP (relocs.txt from:0x020200c8 kind:load
 * to:0x020c675c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c675c-0x020c6784.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhChildKeyShareFailedText[40] = "WH_StateInStartChildKeyShare failed\n";
