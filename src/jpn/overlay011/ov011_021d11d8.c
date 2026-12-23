/* func_ov011_021d11d8: stride-40 record read — return bit 8 of
 * record[i].field[0x18] (the same word as 021d112c and 021d114c, different bit).
 */

extern char data_ov011_021d4580[];

unsigned int func_ov011_021d11d8(int i) {
    int v = *(int *)(data_ov011_021d4580 + i * 0x28 + 0x18);
    return (unsigned int)(v << 23) >> 31;
}
