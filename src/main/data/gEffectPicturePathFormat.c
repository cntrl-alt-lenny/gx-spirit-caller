/* gEffectPicturePathFormat (28 bytes, 4-aligned): OS_SPrintf-style format string.
 * "/Duel2D/eff16_%02d.LZ5bg" (24 chars + NUL, zero-padded to 28 bytes
 * (automatic from array size > literal length)).
 * Reader(s): CardText_LoadEffectPicture (relocs.txt from:0x0202d550 kind:load
 * to:0x020c6d28).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020c6d28-0x020c6d44.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gEffectPicturePathFormat[28] = "/Duel2D/eff16_%02d.LZ5bg";
