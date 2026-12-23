struct State {
    char pad[0xf7c];
    unsigned value:8;
    unsigned rest:24;
};
extern struct State data_ov000_021c8bac;

int func_ov000_021b2ca8(void) {
    return data_ov000_021c8bac.value == 0;
}
