/* gDwcNetCheckAllocBodyWayportLabel (32 bytes, 4-aligned): string constant.
 * "ALLOC DWCnetcheck->body_wayport" (31 chars + NUL).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043158 kind:load
 * to:0x020feaa0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feaa0-0x020feac0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckAllocBodyWayportLabel[32] = "ALLOC DWCnetcheck->body_wayport";
