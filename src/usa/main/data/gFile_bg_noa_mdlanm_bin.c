/* gFile_bg_noa_mdlanm_bin + gFile_bg_noa_texanm_bin (18+18=36 bytes): two independently-referenced
 * string constants, composed into one TU because neither is individually 4-aligned. No outgoing relocs
 * from inside either member's own span (plain text, not pointers) -- relocs.txt cross-checked over
 * 0x020dad1c-0x020dad40. Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_bg_noa_mdlanm_bin[18] = "bg_noa_mdlanm.bin";
char gFile_bg_noa_texanm_bin[18] = "bg_noa_texanm.bin";
