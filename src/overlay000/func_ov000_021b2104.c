struct Ov000State { char pad0[0x1f74]; unsigned : 21; unsigned mode : 2; unsigned : 9; };

extern struct Ov000State data_ov000_021c7c8c;
extern char *func_ov000_021b11f4(int id, int unused);
extern void func_ov000_021adc50(int arg);

int func_ov000_021b2104(int *args) {
    struct Ov000State *state = &data_ov000_021c7c8c;

    if (args[0] == -1)
        func_ov000_021adc50(0);
    else
        func_ov000_021adc50((int)func_ov000_021b11f4(args[0], -1));
    state->mode = args[1];
    return 1;
}
