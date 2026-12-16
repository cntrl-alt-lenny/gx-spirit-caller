typedef struct {
    unsigned char pad[0x1c];
    unsigned flags : 6;
    unsigned width : 6;
    unsigned height : 6;
    unsigned rest : 14;
} State;

void func_ov000_021b342c(const State *state, unsigned *width, unsigned *height) {
    *width = (state->width + 3) & ~3;
    *height = state->height;
}
