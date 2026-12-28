/* gDwcNetCheckHotSpotResponseKey (16 bytes, 4-aligned): string constant.
 * "HotSpotResponse" (15 chars + NUL).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x0204310c kind:load
 * to:0x020feafc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feafc-0x020feb0c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcNetCheckHotSpotResponseKey[16] = "HotSpotResponse";
