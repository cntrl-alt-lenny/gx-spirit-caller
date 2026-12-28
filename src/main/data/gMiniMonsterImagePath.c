/* gMiniMonsterImagePath (28 bytes, 4-aligned): string constant.
 * "monmini/monmini_image.bin" (25 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): MonsterPicture_Load (relocs.txt from:0x0202c72c kind:load
 * to:0x020c6b74).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6b74-0x020c6b90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gMiniMonsterImagePath[28] = "monmini/monmini_image.bin";
