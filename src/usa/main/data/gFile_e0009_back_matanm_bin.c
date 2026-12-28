/* gFile_e0009_back_matanm_bin + gFile_e0009_back_texanm_bin (22+22=44 bytes): two independently-
 * referenced string constants, composed into one TU because neither is individually 4-aligned. No
 * outgoing relocs from inside either member's own span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020d71d0-0x020d71fc. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_e0009_back_matanm_bin[22] = "e0009_back_matanm.bin";
char gFile_e0009_back_texanm_bin[22] = "e0009_back_texanm.bin";
