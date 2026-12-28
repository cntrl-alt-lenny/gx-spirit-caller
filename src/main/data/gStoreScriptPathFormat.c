/* gStoreScriptPathFormat (24 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/BSC/ACDM_%s_%s.bysc" (20 chars + NUL, zero-padded to 24 bytes
 * (automatic from array size > literal length)).
 * Reader(s): Store_GetScriptPath (relocs.txt from:0x0201a820 kind:load
 * to:0x020c5c90).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c5c90-0x020c5ca8.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gStoreScriptPathFormat[24] = "/BSC/ACDM_%s_%s.bysc";
