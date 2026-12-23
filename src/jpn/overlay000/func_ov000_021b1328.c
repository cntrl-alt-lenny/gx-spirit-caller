struct State {
    unsigned char pad[0xfc0];
    unsigned :20;
    unsigned flag20:1;
};

extern struct State data_ov000_021c8b60;

int func_ov000_021b1328(void) {
    return data_ov000_021c8b60.flag20;
}
