struct State {
    char pad[0xf7c];
    unsigned :11;
    unsigned flag11:1;
    unsigned :20;
};

extern struct State data_ov000_021c8bac;

int func_ov000_021b1ca8(void) {
    return data_ov000_021c8bac.flag11;
}
