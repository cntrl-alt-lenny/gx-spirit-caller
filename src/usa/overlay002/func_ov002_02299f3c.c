/* func_ov002_02299f3c: u16 table lookup, indexed by (arg << 1).
 *
 * The `lsl #1` + ldrh with byte offset means each table entry is 2 bytes
 * indexed by argument directly (i.e. table[i] where stride=2).
 */

extern unsigned short data_ov002_022ca260[];

unsigned short func_ov002_02299f3c(int i) {
    return data_ov002_022ca260[i];
}
