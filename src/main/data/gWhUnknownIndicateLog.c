/* gWhUnknownIndicateLog (32 bytes, 4-aligned): OS_SPrintf-style format string.
 * "unknown indicate, state = %d\n" (29 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Wh_OnParentEvent (relocs.txt from:0x0201f4d0 kind:load
 * to:0x020c6530); Wh_OnParentPackets (relocs.txt from:0x0201f688 kind:load
 * to:0x020c6530); WH_StateOutStartChildMP (relocs.txt from:0x020200d4 kind:load
 * to:0x020c6530).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6530-0x020c6550.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWhUnknownIndicateLog[32] = "unknown indicate, state = %d\n";
