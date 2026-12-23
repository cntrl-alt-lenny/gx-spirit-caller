/* func_ov011_021d0ea8: stride-40 record read — return low byte of
 * record[i].field[0xc].
 */

extern char data_ov011_021d4580[];

unsigned int func_ov011_021d0ea8(int i) {
    int v = *(int *)(data_ov011_021d4580 + i * 0x28 + 0xc);
    return (unsigned int)(v << 24) >> 24;
}
