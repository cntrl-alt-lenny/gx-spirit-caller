struct State {
    char pad[0xf88];
    int value;
};

struct History {
    char pad[0xb7c];
    int current;
    int previous;
};

extern struct State data_ov000_021c8bac;
extern struct History data_02103fcc;
extern int func_0203737c(int a, int b, int c, int d);

int func_ov000_021b29e0(void) {
    int value = data_ov000_021c8bac.value;

    data_02103fcc.previous = data_02103fcc.current;
    data_02103fcc.current = value;
    func_0203737c(value, 1, 0, -1);
    return 1;
}
