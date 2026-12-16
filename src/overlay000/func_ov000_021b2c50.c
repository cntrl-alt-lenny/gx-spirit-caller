struct State {
    char pad[0xf78];
    unsigned :8;
    signed previous:8;
    signed current:8;
    unsigned step:8;
    unsigned remaining:8;
    unsigned active:1;
    unsigned mask:2;
    unsigned :21;
};

struct Context {
    char pad[0x1000];
    struct State state;
};

extern struct State data_ov000_021c8c8c;
extern struct Context data_ov000_021c7c8c;
extern int func_020b3870(int a, int b);
extern void func_ov000_021ab62c(int idx, int a, int b);
extern void func_ov000_021ab5d8(int idx, int a, int b);

int func_ov000_021b2c50(int *args) {
    struct State *state = &data_ov000_021c8c8c;
    struct Context *ctx = &data_ov000_021c7c8c;
    int low, high;

    state->previous = state->current;
    state->current = args[1];
    state->remaining = 0xff;
    ctx->state.step = args[2] ? func_020b3870(0xff, args[2]) : 0xff;
    ctx->state.mask = 0;

    low = args[0] & 0xff;
    if (low) {
        func_ov000_021ab62c(1, 0x3f, 0x3f);
        func_ov000_021ab5d8(1, low, 0x21);
        ctx->state.mask |= 2;
    }
    high = args[0] >> 8;
    if (high) {
        func_ov000_021ab62c(0, 0x3f, 0x3f);
        func_ov000_021ab5d8(0, high, 0x21);
        ctx->state.mask |= 1;
    }
    ctx->state.active = 1;
    return 1;
}
