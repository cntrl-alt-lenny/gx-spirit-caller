/* gSocIpAddressFormat (12 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%d.%d.%d.%d" (11 chars + NUL).
 * Reader(s): SOC_InetNtoP (relocs.txt from:0x0206e71c kind:load
 * to:0x02101e94).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101e94-0x02101ea0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gSocIpAddressFormat[12] = "%d.%d.%d.%d";
