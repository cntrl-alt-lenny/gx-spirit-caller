struct State {
    unsigned char pad[0xfc0];
    unsigned :20;
    unsigned flag20:1;
};

extern struct State data_ov000_021c8c40;

int func_ov000_021b1414(void) {
    return data_ov000_021c8c40.flag20;
}
