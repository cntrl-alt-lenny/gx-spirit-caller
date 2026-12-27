/* data_02101db0 (16 bytes, 4-aligned): string constant.
 * "sb_serverlist.c" (15 chars + NUL).
 * Reader(s): GsServerList_ProcessListUpdates (relocs.txt from:0x020698f4 kind:load
 * to:0x02101db0); func_02069ec4 (relocs.txt from:0x0206a30c kind:load
 * to:0x02101db0); func_0206a7b0 (relocs.txt from:0x0206a8b8 kind:load
 * to:0x02101db0); +3 more reader(s), same relocs.txt to:0x02101db0.
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101db0-0x02101dc0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_02101db0[16] = "sb_serverlist.c";
