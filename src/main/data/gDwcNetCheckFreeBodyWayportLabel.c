/* gDwcNetCheckFreeBodyWayportLabel (32 bytes, 4-aligned): string constant.
 * "FREE DWCnetcheck->body_wayport" (30 chars + NUL, zero-padded to 32 bytes
 * (automatic from array size > literal length)).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043110 kind:load
 * to:0x020feb0c); DwcNetCheck_FreeResources (relocs.txt from:0x020433c8 kind:load
 * to:0x020feb0c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feb0c-0x020feb2c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckFreeBodyWayportLabel[32] = "FREE DWCnetcheck->body_wayport";
