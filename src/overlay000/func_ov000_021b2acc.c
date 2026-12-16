struct State {
    char pad[0xf88];
    int value;
};

struct History {
    char pad[0xb7c];
    int current;
    int previous;
};

extern struct State data_ov000_021c8c8c;
extern struct History data_021040ac;
extern int func_020373cc(int a, int b, int c, int d);

int func_ov000_021b2acc(void) {
    int value = data_ov000_021c8c8c.value;

    data_021040ac.previous = data_021040ac.current;
    data_021040ac.current = value;
    func_020373cc(value, 1, 0, -1);
    return 1;
}
