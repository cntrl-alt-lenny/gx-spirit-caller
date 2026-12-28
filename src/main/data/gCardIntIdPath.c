/* gCardIntIdPath (20 bytes, 4-aligned): string constant.
 * "bin/CARD_IntID.bin" (18 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): CardData_Load (relocs.txt from:0x0202af24 kind:load
 * to:0x020c6990).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6990-0x020c69a4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gCardIntIdPath[20] = "bin/CARD_IntID.bin";
