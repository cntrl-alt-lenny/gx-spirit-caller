/* data_020fe7cc (4 bytes, 4-aligned): file/archive path string. "/" (1 chars + NUL, zero-padded to 4
 * bytes (automatic from array size > literal length)). No outgoing relocs in this span (plain text,
 * not pointers) -- relocs.txt cross-checked over 0x020fe7cc-0x020fe7d0. Not const: ground truth
 * section is .data (delinks.txt); matches this wave's canonical non-const char[] convention
 * (data_ov008_021b263c.c).
 */
char data_020fe7cc[4] = "/";
