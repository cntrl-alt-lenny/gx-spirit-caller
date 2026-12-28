/* gDwcHttpContentLengthFormat (4 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%d" (2 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): DwcHttp_FinishHeaders (relocs.txt from:0x02042060 kind:load
 * to:0x020fe9d0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe9d0-0x020fe9d4.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcHttpContentLengthFormat[4] = "%d";
