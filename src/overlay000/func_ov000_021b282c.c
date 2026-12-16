typedef struct {
    char _pad[0xf84];
    unsigned int f_f84 : 4;
    unsigned int rest : 28;
} state_t;

extern state_t data_ov000_021c8c8c;

void func_ov000_021b282c(unsigned int value) {
    data_ov000_021c8c8c.f_f84 = value;
}
