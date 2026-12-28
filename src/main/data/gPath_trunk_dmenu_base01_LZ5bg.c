/* gPath_trunk_dmenu_base01_LZ5bg + gPath_trunk_dmenu_base02_LZ5bg (26+26=52 bytes): two
 * independently-referenced string constants, composed into one TU because
 * neither is individually 4-aligned.
 * Composed TU (cm-restock-carve-11):
 * span 0x020fa670-0x020fa6a4 (52 bytes) is 4-aligned at both ends; neither
 * member is individually 4-aligned alone (Pattern 1 does not apply). Members
 * are the SAME size (26 B each) -- mwcc preserves declaration order for
 * equal-size top-level globals (confirmed extensively,
 * cm-restock-carve-3/4/5).
 * Readers: gPath_trunk_dmenu_base01_LZ5bg: a DATA pointer table containing 0x020fabc0
 * (relocs.txt from:0x020fabc0 kind:load to:0x020fa670). gPath_trunk_dmenu_base02_LZ5bg: a DATA
 * pointer table containing 0x020fabe0 (relocs.txt from:0x020fabe0 kind:load
 * to:0x020fa68a).
 * No outgoing relocs from inside either member's own span (plain text, not
 * pointers) -- relocs.txt cross-checked over 0x020fa670-0x020fa6a4.
 * Not const: ground truth section is .data (delinks.txt); matches this wave's
 * canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gPath_trunk_dmenu_base01_LZ5bg[26] = "/trunk/dmenu_base01.LZ5bg";
char gPath_trunk_dmenu_base02_LZ5bg[26] = "/trunk/dmenu_base02.LZ5bg";
