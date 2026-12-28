/* gWhChildDisconnectedBySelfLog (60 bytes, 4-aligned): OS_SPrintf-style format string. "StartParent -
 * child (aid 0x%x) disconnected from myself\n" (56 chars + NUL, zero-padded to 60 bytes (automatic
 * from array size > literal length)). Reader(s): No outgoing relocs in this span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020c6414-0x020c6450. Not const: ground truth section is
 * .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gWhChildDisconnectedBySelfLog[60] = "StartParent - child (aid 0x%x) disconnected from myself\n";
