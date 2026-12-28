/* gWh_StartScanMacLogFormat (56 bytes, 4-aligned): OS_SPrintf-style format string.
 * "WH_StateOutStartScan : MAC=%02x%02x%02x%02x%02x%02x " (52 chars + NUL, zero-padded to 56 bytes
 * (automatic from array size > literal length)). Reader(s): No outgoing relocs in this span (plain
 * text, not pointers) -- relocs.txt cross-checked over 0x020c6504-0x020c653c. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gWh_StartScanMacLogFormat[56] = "WH_StateOutStartScan : MAC=%02x%02x%02x%02x%02x%02x ";
