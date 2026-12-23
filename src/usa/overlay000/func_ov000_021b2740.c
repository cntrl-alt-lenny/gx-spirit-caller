typedef struct {
    char _pad[0xf84];
    unsigned int f_f84 : 4;
    unsigned int rest : 28;
} state_t;

extern state_t data_ov000_021c8bac;

void func_ov000_021b2740(unsigned int value) {
    data_ov000_021c8bac.f_f84 = value;
}
