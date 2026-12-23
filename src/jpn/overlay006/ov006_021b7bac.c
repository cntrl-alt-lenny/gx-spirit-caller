/* func_ov006_021b7bac: indexed signed-halfword load from a global u16 array.
 *
 * 3 insns + 1 pool word = 0x14 bytes.
 */

extern short data_ov006_0224f2c8[];

int func_ov006_021b7bac(int unused, int idx) {
    (void)unused;
    return data_ov006_0224f2c8[idx];
}
