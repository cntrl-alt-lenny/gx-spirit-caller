/* gFile_duel_win_j_mdlanm_bin + gFile_duel_win_j_texanm_bin (22+22=44 bytes): two
 * independently-referenced string constants, composed into one TU because
 * neither is individually 4-aligned.
 * Composed TU (cm-restock-carve-11):
 * span 0x020dc960-0x020dc98c (44 bytes) is 4-aligned at both ends; neither
 * member is individually 4-aligned alone (Pattern 1 does not apply). Members
 * are the SAME size (22 B each) -- mwcc preserves declaration order for
 * equal-size top-level globals (confirmed extensively,
 * cm-restock-carve-3/4/5).
 * Readers: gFile_duel_win_j_mdlanm_bin: a DATA pointer table containing 0x020e0670
 * (relocs.txt from:0x020e0670 kind:load to:0x020dc960). gFile_duel_win_j_texanm_bin: a DATA
 * pointer table containing 0x020e0678 (relocs.txt from:0x020e0678 kind:load
 * to:0x020dc976).
 * No outgoing relocs from inside either member's own span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020dc960-0x020dc98c.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_duel_win_j_mdlanm_bin[22] = "duel_win_j_mdlanm.bin";
char gFile_duel_win_j_texanm_bin[22] = "duel_win_j_texanm.bin";
