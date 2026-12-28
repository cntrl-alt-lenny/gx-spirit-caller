/* gFile_e1125_a_lt_mdlanm_bin + gFile_e1125_a_lt_matanm_bin (22+22=44 bytes): two independently-
 * referenced string constants, composed into one TU because neither is individually 4-aligned. No
 * outgoing relocs from inside either member's own span (plain text, not pointers) -- relocs.txt cross-
 * checked over 0x020d9708-0x020d9734. Not const: ground truth section is .data (delinks.txt); matches
 * this wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_e1125_a_lt_mdlanm_bin[22] = "e1125_a_lt_mdlanm.bin";
char gFile_e1125_a_lt_matanm_bin[22] = "e1125_a_lt_matanm.bin";
