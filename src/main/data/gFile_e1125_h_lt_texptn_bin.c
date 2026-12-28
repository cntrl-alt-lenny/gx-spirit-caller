/* gFile_e1125_h_lt_texptn_bin + gPath_effect_e1130_narc (22+22=44 bytes): two
 * independently-referenced string constants, composed into one TU because
 * neither is individually 4-aligned.
 * Composed TU (cm-restock-carve-11):
 * span 0x020d98f4-0x020d9920 (44 bytes) is 4-aligned at both ends; neither
 * member is individually 4-aligned alone (Pattern 1 does not apply). Members
 * are the SAME size (22 B each) -- mwcc preserves declaration order for
 * equal-size top-level globals (confirmed extensively,
 * cm-restock-carve-3/4/5).
 * Readers: gFile_e1125_h_lt_texptn_bin: a DATA pointer table containing 0x020de734
 * (relocs.txt from:0x020de734 kind:load to:0x020d98f4). gPath_effect_e1130_narc: a DATA
 * pointer table containing 0x020de74c (relocs.txt from:0x020de74c kind:load
 * to:0x020d990a).
 * No outgoing relocs from inside either member's own span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020d98f4-0x020d9920.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gFile_e1125_h_lt_texptn_bin[22] = "e1125_h_lt_texptn.bin";
char gPath_effect_e1130_narc[22] = "/effect/e1130.narc.LZ";
