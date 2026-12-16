struct State {
    char pad[0xf7c];
    unsigned :20;
    unsigned first:8;
    unsigned :4;
    unsigned lowByte:8;
    unsigned nextByte:8;
    unsigned :16;
};

extern struct State data_ov000_021c8c8c;
extern void func_ov000_021af4d8(int a, int b, int c);

int func_ov000_021b27c0(void) {
    struct State *state = &data_ov000_021c8c8c;
    func_ov000_021af4d8(state->first, state->lowByte, state->nextByte);
    return 1;
}
