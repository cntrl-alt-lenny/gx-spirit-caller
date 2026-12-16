struct State {
    char pad[0xf7c];
    unsigned :11;
    unsigned flag11:1;
    unsigned :20;
};

extern struct State data_ov000_021c8c8c;

int func_ov000_021b1d94(void) {
    return data_ov000_021c8c8c.flag11;
}
