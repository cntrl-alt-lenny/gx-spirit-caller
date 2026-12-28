/* gDwcMatchHostPlayerCountKey (4 bytes, 4-aligned): string constant. "SCN" (3 chars + NUL). Reader(s):
 * Not const: ground truth section is .data (delinks.txt); matches this wave's canonical non-const
 * char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gDwcMatchHostPlayerCountKey[4] = "SCN";
