/* gDwcMatchNumberFormat (4 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%u" (2 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): DwcMatch_HandleNatResult (relocs.txt from:0x02049d64 kind:load
 * to:0x020ff968); DwcMatch_SendMatchCommand (relocs.txt from:0x0204ec88 kind:load
 * to:0x020ff968); DwcMatch_PublishHostCapacity (relocs.txt from:0x0204f8e0 kind:load
 * to:0x020ff968); +1 more reader(s), same relocs.txt to:0x020ff968.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ff968-0x020ff96c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchNumberFormat[4] = "%u";
