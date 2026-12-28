/* gDwcAuthLanguageFormat (8 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%02x" (4 chars + NUL, zero-padded to 8 bytes (automatic from array size
 * > literal length)).
 * Reader(s): DwcAuth_FormatDeviceFields (relocs.txt from:0x02040c88 kind:load
 * to:0x020fe74c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020fe74c-0x020fe754.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcAuthLanguageFormat[8] = "%02x";
