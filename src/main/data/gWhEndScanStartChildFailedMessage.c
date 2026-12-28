/* gWhEndScanStartChildFailedMessage (40 bytes, 4-aligned): string constant.
 * "WH_StateOutEndScan : startchild failed\n" (39 chars + NUL).
 * Reader(s): WH_StateOutEndScan (relocs.txt from:0x0201fc68 kind:load
 * to:0x020c6670).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6670-0x020c6698.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhEndScanStartChildFailedMessage[40] = "WH_StateOutEndScan : startchild failed\n";
