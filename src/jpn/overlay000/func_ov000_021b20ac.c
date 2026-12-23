struct State {
    char pad[0xf84];
    unsigned :4;
    unsigned field:2;
    unsigned :26;
};

extern struct State data_ov000_021c8bac;

void func_ov000_021b20ac(unsigned value) {
    data_ov000_021c8bac.field = value;
}
