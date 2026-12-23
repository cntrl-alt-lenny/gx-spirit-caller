/* data_02102a78 (4 bytes, 4-aligned): string constant.
 * "INF" (3 chars + NUL).
 * Reader(s): double2hex (relocs.txt from:0x020a84ac kind:load
 * to:0x02102a78); float2str (relocs.txt from:0x020a8d34 kind:load
 * to:0x02102a78).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02102a78-0x02102a7c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_02102a78[4] = "INF";
