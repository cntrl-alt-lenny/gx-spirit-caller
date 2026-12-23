struct State {
    char pad[0xf80];
    unsigned lowByte:8;
    unsigned :24;
};

extern struct State data_ov000_021c8bac;

int func_ov000_021b26bc(void) {
    return data_ov000_021c8bac.lowByte;
}
