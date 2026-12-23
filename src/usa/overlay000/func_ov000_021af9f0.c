struct Settings {
    char pad[0x20];
    int value;
};
struct State {
    char pad[0x18];
    int value;
};

extern struct Settings data_ov000_021c74ac;
extern struct State data_ov000_021c74b4;
extern void func_ov000_021af6e4(int, int, int, int, int);

void func_ov000_021af9f0(int a, int b, int c, int d) {
    struct State *state = &data_ov000_021c74b4;
    int value = data_ov000_021c74ac.value;

    func_ov000_021af6e4(a, b, c, d, value);
    value += 0x2000;
    if (value > 0xff000)
        value -= 0xff000;
    state->value = value;
}
