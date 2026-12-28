/* gGpiInitializeDebugText (36 bytes, 4-aligned): string constant.
 * "\n\n\n\n\n*************\ngpiInitialize\n" (33 chars + NUL, zero-padded
 * to 36 bytes (automatic from array size > literal length)).
 * Reader(s): Gpi_InitConnection (relocs.txt from:0x02056880 kind:load
 * to:0x020fff40).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fff40-0x020fff64.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGpiInitializeDebugText[36] = "\n\n\n\n\n*************\ngpiInitialize\n";
