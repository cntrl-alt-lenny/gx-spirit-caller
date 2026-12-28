/* gStoreCommonScriptPathFormat (20 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/BSC/ACDM_%s.bysc" (17 chars + NUL, zero-padded to 20 bytes (automatic
 * from array size > literal length)).
 * Reader(s): Store_GetScriptPath (relocs.txt from:0x0201a81c kind:load
 * to:0x020c5c7c).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5c7c-0x020c5c90.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gStoreCommonScriptPathFormat[20] = "/BSC/ACDM_%s.bysc";
