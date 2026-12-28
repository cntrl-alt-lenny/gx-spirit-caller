/* gWh_AlreadyIdleLog (28 bytes, 4-aligned): string constant. "already WH_SYSSTATE_IDLE\n" (25 chars +
 * NUL, zero-padded to 28 bytes (automatic from array size > literal length)). Reader(s): No outgoing
 * relocs in this span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020c6760-0x020c677c. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gWh_AlreadyIdleLog[28] = "already WH_SYSSTATE_IDLE\n";
