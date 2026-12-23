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

extern struct State data_ov000_021c7bac;
extern struct History data_02103fcc;
extern int func_0203737c(int a, int b, int c, int d);
extern void func_ov000_021b2760(void);

int func_ov000_021b27e8(int *arg) {
    int value = *arg;
    struct State *state = &data_ov000_021c7bac;

    if (value == -1) {
        switch (state->mode) {
        case 1:
            data_02103fcc.previous = data_02103fcc.current;
            data_02103fcc.current = 0x23;
            func_0203737c(0x23, 1, 0, -1);
            break;
        case 0:
        case 2:
            func_ov000_021b2760();
            break;
        }
    } else {
        data_02103fcc.previous = data_02103fcc.current;
        data_02103fcc.current = value;
        func_0203737c(value, 1, 0, -1);
    }
    return 1;
}
