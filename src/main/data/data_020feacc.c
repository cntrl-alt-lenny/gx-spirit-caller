/* data_020feacc (32 bytes, 4-aligned): string constant.
 * "https://nas.nintendowifi.net/ac" (31 chars + NUL).
 * Reader(s): DwcNetCheck_RunWorker (relocs.txt from:0x02043100 kind:load
 * to:0x020feacc).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x020feacc-0x020feaec.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (data_ov008_021b275c.c).
 */
char data_020feacc[32] = "https://nas.nintendowifi.net/ac";
