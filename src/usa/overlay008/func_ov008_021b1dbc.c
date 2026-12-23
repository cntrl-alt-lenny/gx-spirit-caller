/* func_ov008_021b1dbc: double-deref + read offset 0x5c. */

extern char *data_ov008_021b25ec;

int func_ov008_021b1dbc(void) {
    return *(int *)(data_ov008_021b25ec + 0x5c);
}
