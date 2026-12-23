typedef struct {
    char         _pad0[0x30];
    unsigned int f_30_0:8;
    unsigned int f_30_8:8;
    unsigned int f_30_16:5;
    unsigned int f_30_21:4;
} state_ov000_021b06fc_t;

extern state_ov000_021b06fc_t data_ov000_021c74ac;

void func_ov000_021b0610(int *a, int *b, int *c, int *d) {
    *a = data_ov000_021c74ac.f_30_0;
    *b = data_ov000_021c74ac.f_30_8;
    *c = data_ov000_021c74ac.f_30_16;
    *d = data_ov000_021c74ac.f_30_21;
}
