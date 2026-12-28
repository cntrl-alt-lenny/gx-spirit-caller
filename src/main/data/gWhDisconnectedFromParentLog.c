/* gWhDisconnectedFromParentLog (28 bytes, 4-aligned): string constant.
 * "Disconnected from Parent\n" (25 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Wh_OnChildEvent (relocs.txt from:0x0201ff24 kind:load
 * to:0x020c6728).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6728-0x020c6744.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhDisconnectedFromParentLog[28] = "Disconnected from Parent\n";
