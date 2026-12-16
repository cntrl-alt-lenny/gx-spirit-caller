struct Settings {
    char pad[0x20];
    int value;
};
struct State {
    char pad[0x18];
    int value;
};

extern struct Settings data_ov000_021c758c;
extern struct State data_ov000_021c7594;
extern void func_ov000_021af7d0(int, int, int, int, int);

void func_ov000_021afadc(int a, int b, int c, int d) {
    struct State *state = &data_ov000_021c7594;
    int value = data_ov000_021c758c.value;

    func_ov000_021af7d0(a, b, c, d, value);
    value += 0x2000;
    if (value > 0xff000)
        value -= 0xff000;
    state->value = value;
}
