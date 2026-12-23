/* func_ov011_021d114c: stride-40 record read — return bit 5 of
 * record[i].field[0x18].
 */

extern char data_ov011_021d4580[];

unsigned int func_ov011_021d114c(int i) {
    int v = *(int *)(data_ov011_021d4580 + i * 0x28 + 0x18);
    return (unsigned int)(v << 26) >> 31;
}
