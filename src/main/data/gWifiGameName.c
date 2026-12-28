/* gWifiGameName (12 bytes, 4-aligned): string constant.
 * "yugiohgx2ds" (11 chars + NUL).
 * Reader(s): Wifi_SetUpGameSession (relocs.txt from:0x02034538 kind:load
 * to:0x020fe46c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe46c-0x020fe478.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWifiGameName[12] = "yugiohgx2ds";
