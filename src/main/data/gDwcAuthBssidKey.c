/* gDwcAuthBssidKey (8 bytes, 4-aligned): string constant.
 * "bssid" (5 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcAuth_AppendRequestFields (relocs.txt from:0x020409a0 kind:load
 * to:0x020fe6b0).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe6b0-0x020fe6b8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthBssidKey[8] = "bssid";
