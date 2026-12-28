/* gGsNatFirstServerHost (28 bytes, 4-aligned): string constant.
 * "natneg1.gs.nintendowifi.net" (27 chars + NUL).
 * Reader(s): GsNat_ResolveServers (relocs.txt from:0x02065924 kind:load
 * to:0x021015a0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021015a0-0x021015bc.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsNatFirstServerHost[28] = "natneg1.gs.nintendowifi.net";
