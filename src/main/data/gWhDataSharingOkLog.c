/* gWhDataSharingOkLog (52 bytes, 4-aligned): string constant.
 * "WH_StateOutStartChildMP : WM_StartDataSharing OK\n" (49 chars + NUL,
 * zero-padded to 52 bytes (automatic from array size > literal length)).
 * Reader(s): WH_StateOutStartChildMP (relocs.txt from:0x020200d0 kind:load
 * to:0x020c6784).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6784-0x020c67b8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhDataSharingOkLog[52] = "WH_StateOutStartChildMP : WM_StartDataSharing OK\n";
