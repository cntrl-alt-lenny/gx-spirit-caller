/* gFile_e1125_e_lt_mdlanm_bin + gFile_e1125_e_lt_matanm_bin (22+22=44 bytes): two
 * independently-referenced string constants, composed into one TU because
 * neither is individually 4-aligned.
 * Composed TU (cm-restock-carve-11):
 * span 0x020d9778-0x020d97a4 (44 bytes) is 4-aligned at both ends; neither
 * member is individually 4-aligned alone (Pattern 1 does not apply). Members
 * are the SAME size (22 B each) -- mwcc preserves declaration order for
 * equal-size top-level globals (confirmed extensively,
 * cm-restock-carve-3/4/5).
 * Readers: gFile_e1125_e_lt_mdlanm_bin: a DATA pointer table containing 0x020de6a4
 * (relocs.txt from:0x020de6a4 kind:load to:0x020d9778). gFile_e1125_e_lt_matanm_bin: a DATA
 * pointer table containing 0x020de6a8 (relocs.txt from:0x020de6a8 kind:load
 * to:0x020d978e).
 * No outgoing relocs from inside either member's own span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020d9778-0x020d97a4.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_e1125_e_lt_mdlanm_bin[22] = "e1125_e_lt_mdlanm.bin";
char gFile_e1125_e_lt_matanm_bin[22] = "e1125_e_lt_matanm.bin";
