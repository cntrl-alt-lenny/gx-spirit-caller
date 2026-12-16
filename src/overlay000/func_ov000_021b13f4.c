typedef struct {
    char _pad0[0xfc0];
    unsigned : 20;
    unsigned flag : 1;
    unsigned : 11;
} state_ov000_021b13f4_t;

extern state_ov000_021b13f4_t data_ov000_021c8c40;

void func_ov000_021b13f4(unsigned int value) {
    data_ov000_021c8c40.flag = value;
}
