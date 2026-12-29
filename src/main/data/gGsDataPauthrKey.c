/* gGsDataPauthrKey (8 bytes, 4-aligned): string constant.
 * "pauthr" (6 chars + NUL, zero-padded to 8 bytes (automatic from array
 * size > literal length)).
 * Reader(s): GsData_HandleAuthReply (relocs.txt from:0x02060b74 kind:load
 * to:0x021013e4).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x021013e4-0x021013ec.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsDataPauthrKey[8] = "pauthr";
