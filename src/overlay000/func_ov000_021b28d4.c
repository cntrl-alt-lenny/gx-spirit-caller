struct State {
    char pad[0x1f84];
    unsigned mode:4;
    unsigned :28;
};

struct History {
    char pad[0xb7c];
    int current;
    int previous;
};

extern struct State data_ov000_021c7c8c;
extern struct History data_021040ac;
extern int func_020373cc(int a, int b, int c, int d);
extern void func_ov000_021b284c(void);

int func_ov000_021b28d4(int *arg) {
    int value = *arg;
    struct State *state = &data_ov000_021c7c8c;

    if (value == -1) {
        switch (state->mode) {
        case 1:
            data_021040ac.previous = data_021040ac.current;
            data_021040ac.current = 0x23;
            func_020373cc(0x23, 1, 0, -1);
            break;
        case 0:
        case 2:
            func_ov000_021b284c();
            break;
        }
    } else {
        data_021040ac.previous = data_021040ac.current;
        data_021040ac.current = value;
        func_020373cc(value, 1, 0, -1);
    }
    return 1;
}
