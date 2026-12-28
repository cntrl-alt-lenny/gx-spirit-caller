/* gGsAvailabilityHostFormat (36 bytes, 4-aligned): OS_SPrintf-style format string.
 * "%s.available.gs.nintendowifi.net" (32 chars + NUL, zero-padded to 36
 * bytes (automatic from array size > literal length)).
 * Reader(s): Gs_StartAvailabilityCheck (relocs.txt from:0x02053a54 kind:load
 * to:0x020ffadc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020ffadc-0x020ffb00.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsAvailabilityHostFormat[36] = "%s.available.gs.nintendowifi.net";
