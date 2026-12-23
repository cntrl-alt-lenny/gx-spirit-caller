/* func_ov006_021b7bc0: 2D-indexed halfword store to the same
 * stride-14 record table as func_ov006_021b7be0. 4 args:
 * leading-unused, record-index, field-index, value. Return 1.
 */

extern char data_ov006_0224f2e0[];

int func_ov006_021b7bc0(int unused, int i, int j, unsigned short v) {
    unsigned short *record;

    (void)unused;
    record = (unsigned short *)(data_ov006_0224f2e0 + i * 14);
    record[j] = v;
    return 1;
}
