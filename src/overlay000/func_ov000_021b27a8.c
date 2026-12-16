struct State {
    char pad[0xf80];
    unsigned lowByte:8;
    unsigned :24;
};

extern struct State data_ov000_021c8c8c;

int func_ov000_021b27a8(void) {
    return data_ov000_021c8c8c.lowByte;
}
