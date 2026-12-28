/* gEffectPicturePathFormat (28 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/Duel2D/eff16_%02d.LZ5bg" (24 chars + NUL, zero-padded to 28 bytes (automatic from array size >
 * literal length)). Reader(s): No outgoing relocs in this span (plain text, not pointers) --
 * relocs.txt cross-checked over 0x020c6c48-0x020c6c64. Not const: ground truth section is .data
 * (delinks.txt); matches this wave's canonical non-const char[] convention
 * (gOv008_CardPicturePathFormat.c).
 */
char gEffectPicturePathFormat[28] = "/Duel2D/eff16_%02d.LZ5bg";
