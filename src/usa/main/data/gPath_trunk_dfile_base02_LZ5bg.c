/* gPath_trunk_dfile_base02_LZ5bg + gPath_trunk_dfile_base03_LZ5bg (26+26=52 bytes): two independently-
 * referenced string constants, composed into one TU because neither is individually 4-aligned. No
 * outgoing relocs from inside either member's own span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020fa5f8-0x020fa62c. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gPath_trunk_dfile_base02_LZ5bg[26] = "/trunk/dfile_base02.LZ5bg";
char gPath_trunk_dfile_base03_LZ5bg[26] = "/trunk/dfile_base03.LZ5bg";
