typedef struct {
    unsigned char pad[0x1c];
    unsigned flag : 1;
    unsigned rest : 31;
} State;

void func_ov000_021b3414(State *state, unsigned value) {
    state->flag = value;
}
