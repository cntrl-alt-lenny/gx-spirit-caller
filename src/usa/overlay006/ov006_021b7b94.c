/* func_ov006_021b7b94: indexed halfword store to a global u16 array, return 1. */

extern unsigned short data_ov006_0224f2c8[];

int func_ov006_021b7b94(int unused, int idx, unsigned short value) {
    (void)unused;
    data_ov006_0224f2c8[idx] = value;
    return 1;
}
