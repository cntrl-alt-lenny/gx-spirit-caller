/* gDwcAuthSsidFieldName (8 bytes, 4-aligned): string constant.
 * "ssid" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409c8 kind:load
 * to:0x020fe700).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe700-0x020fe708.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthSsidFieldName[8] = "ssid";
