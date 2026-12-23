struct Ov000State {
    char pad[0xf74];
    unsigned : 23;
    signed previous : 8;
    unsigned : 1;
    signed current : 8;
    unsigned : 16;
    unsigned step : 8;
    unsigned value : 8;
    unsigned flag : 1;
    unsigned mask : 2;
    unsigned : 21;
};

struct Overlay {
    char pad[0x1000];
    struct Ov000State state;
};

extern struct Ov000State data_ov000_021c8bac;
extern struct Overlay data_ov000_021c7bac;
extern void func_ov000_021ab440(int idx, int val);
extern void func_ov000_021ab484(int idx, int val);

int func_ov000_021b2a1c(int *args) {
    struct Overlay *overlay = &data_ov000_021c7bac;
    int high;

    data_ov000_021c8bac.previous = data_ov000_021c8bac.current;
    data_ov000_021c8bac.current = args[1];
    data_ov000_021c8bac.value = 0xff;
    overlay->state.step = args[2] ? 0xff / args[2] : 0xff;
    overlay->state.mask = 0;
    if (args[0] & 0xff) {
        func_ov000_021ab484(1, 0x3f);
        func_ov000_021ab440(1, (args[0] & 0xff) | 0x20);
        overlay->state.mask |= 2;
    }
    high = args[0] >> 8;
    if (high) {
        func_ov000_021ab484(0, 0x3f);
        func_ov000_021ab440(0, high | 0x20);
        overlay->state.mask |= 1;
    }
    overlay->state.flag = 0;
    return 1;
}
