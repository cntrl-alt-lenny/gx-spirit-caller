typedef struct {
    unsigned *pc;
    int timer;
    char pad[0x40];
    unsigned *active[4];
    unsigned *stack[4];
} State;
extern int func_0202246c(void *base, int mode, int val);

int func_020223dc(State *s, unsigned flags, int c, int b) {
    int v = func_0202246c(s, 1, c);
    if (flags & 1) {
        if (v == b) {
            return 1;
        }
    }
    if (flags & 2) {
        if (v != b) {
            return 1;
        }
    }
    if (flags & 4) {
        if (v > b) {
            return 1;
        }
    }
    if (flags & 8) {
        if (v < b) {
            return 1;
        }
    }
    if (flags & 0x10) {
        if (v & b) {
            return 1;
        }
    }
    if (flags & 0x20) {
        if (!(v & b)) {
            return 1;
        }
    }
    return 0;
}
