/* gWh_StartChildMpFailedLog (32 bytes, 4-aligned): string constant.
 * "WH_StateInStartChildMP failed\n" (30 chars + NUL, zero-padded to 32
 * bytes (automatic from array size > literal length)).
 * Reader(s): Wh_OnChildEvent (relocs.txt from:0x0201ff20 kind:load
 * to:0x020c6708).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6708-0x020c6728.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWh_StartChildMpFailedLog[32] = "WH_StateInStartChildMP failed\n";
