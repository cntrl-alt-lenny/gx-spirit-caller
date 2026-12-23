/* func_ov011_021d0e54: stride-40 record read — return bits 13..23
 * (11-bit field) of record[i].field[0x8] where records are 40 bytes.
 */

extern char data_ov011_021d4580[];

unsigned int func_ov011_021d0e54(int i) {
    int v = *(int *)(data_ov011_021d4580 + i * 0x28 + 0x8);
    return (unsigned int)(v << 13) >> 24;
}
