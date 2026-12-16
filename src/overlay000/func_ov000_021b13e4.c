typedef struct {
    char         _pad0[0xfa0];
    unsigned int f_fa0;
} state_ov000_021b13e4_t;

extern state_ov000_021b13e4_t data_ov000_021c8c40;

unsigned int func_ov000_021b13e4(void) {
    return data_ov000_021c8c40.f_fa0;
}
